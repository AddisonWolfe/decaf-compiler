/**
 * @file p5-regalloc.c
 * @brief Compiler phase 5: register allocation
 */
#include "p5-regalloc.h"

/**
 * AI Statement: 
 *    Ai was used to help generate the test suite, to resolve recursion issues (became the local stack allocator concept)
 *    and Copilot inline suggestions were on during development.
 */

//Global variables for register allocation
int name[MAX_PHYSICAL_REGS];      
int offset[MAX_VIRTUAL_REGS];     
int next_stack_offset = 0;  
ILOCInsn* current_instruction = NULL;
ILOCInsn* prev_insn = NULL;
ILOCInsn* local_allocator = NULL;
int INFINITY = 1 << 30;
int PHYSICAL_REG_COUNT;



int dist(int vr);
int allocate(int vr);
int ensure(int vr);
void spill(int pr);


/**
 * @brief Replace a virtual register id with a physical register id
 * 
 * Every virtual register operand with ID "vr" will be replaced by a physical
 * register operand with ID "pr" in the given instruction.
 * 
 * @param vr Virtual register id that should be replaced
 * @param pr Physical register id that it should be replaced by
 * @param isnsn Instruction to modify
 */
void replace_register(int vr, int pr, ILOCInsn* insn)
{
    for (int i = 0; i < 3; i++) {
        if (insn->op[i].type == VIRTUAL_REG && insn->op[i].id == vr) {
            insn->op[i].type = PHYSICAL_REG;
            insn->op[i].id = pr;
        }
    }
}

/**
 * @brief Insert a store instruction to spill a register to the stack
 * 
 * We need to allocate a new slot in the stack from for the current
 * function, so we need a reference to the local allocator instruction.
 * This instruction will always be the third instruction in a function
 * and will be of the form "add SP, -X => SP" where X is the current
 * stack frame size.
 * 
 * @param pr Physical register id that should be spilled
 * @param prev_insn Reference to an instruction; the new instruction will be
 * inserted directly after this one
 * @param local_allocator Reference to the local frame allocator instruction
 * @returns BP-based offset where the register was spilled
 */
int insert_spill(int pr, ILOCInsn* prev_insn, ILOCInsn* local_allocator)
{
    /* adjust stack frame size to add new spill slot */
    int bp_offset = local_allocator->op[1].imm - WORD_SIZE;
    local_allocator->op[1].imm = bp_offset;

    /* create store instruction */
    ILOCInsn* new_insn = ILOCInsn_new_3op(STORE_AI,
            physical_register(pr), base_register(), int_const(bp_offset));

    /* insert into code */
    new_insn->next = prev_insn->next;
    prev_insn->next = new_insn;

    return bp_offset;
}

/**
 * @brief Insert a load instruction to load a spilled register
 * 
 * @param bp_offset BP-based offset where the register value is spilled
 * @param pr Physical register where the value should be loaded
 * @param prev_insn Reference to an instruction; the new instruction will be
 * inserted directly after this one
 */
void insert_load(int bp_offset, int pr, ILOCInsn* prev_insn)
{
    /* create load instruction */
    ILOCInsn* new_insn = ILOCInsn_new_3op(LOAD_AI,
            base_register(), int_const(bp_offset), physical_register(pr));

    /* insert into code */
    new_insn->next = prev_insn->next;
    prev_insn->next = new_insn;
}

/**
 * @brief Initialize the register allocator data structures
 */
void init_allocator() {
    for (int pr = 0; pr < PHYSICAL_REG_COUNT; pr++)
        name[pr] = -1;

    for (int vr = 0; vr < MAX_VIRTUAL_REGS; vr++)
        offset[vr] = -1;
}

/**
 * @brief Ensure that a virtual register is in a physical register
 */
int ensure(int vr)
{
    //If vr is already in a physical register, return it
    for (int pr = 0; pr < PHYSICAL_REG_COUNT; pr++) {
        if (name[pr] == vr) {
            return pr;
        }
    }

    //vr is not currently in a physical register → allocate one
    int pr = allocate(vr);

    //If vr has been spilled before, reload it
    if (offset[vr] != -1) {
        insert_load(offset[vr], pr, prev_insn);
    }
    return pr;
}

/**
 * @brief Allocate a physical register for a virtual register
 */
int allocate(int vr)
{

    //Check for free physical register
    for (int pr = 0; pr < PHYSICAL_REG_COUNT; pr++) {
        if (name[pr] == -1) {
            name[pr] = vr;
            return pr;
        }
    }

    //Determine which physical register to spill 
    int max_dist = -1;
    int pr_to_spill = -1;
    for(int pr=0; pr<PHYSICAL_REG_COUNT; pr++){
        int curr_vr = name[pr];
        int curr_dist = dist(curr_vr);
        if(curr_dist > max_dist){
            max_dist = curr_dist;   
            pr_to_spill = pr;                        
        }
    }

    //Spill the chosen physical register
    spill(pr_to_spill);
    name[pr_to_spill] = vr;
    return pr_to_spill;

}


/**
 * @brief Calculate the distance to the next use of a virtual register
 * @param vr Virtual register 
 */
int dist(int vr) {

    int d = 1;
    for (ILOCInsn* next = current_instruction->next;
         next != NULL;
         next = next->next, d++) {

        for (int i = 0; i < 3; i++) {
            if (next->op[i].type == VIRTUAL_REG &&
                next->op[i].id == vr) {
                return d;
            }
        }
    }
    return INFINITY;
}

/**
 * @brief Spill the contents of a physical register to the stack
 * @param pr Physical register to spill
 */
void spill(int pr)
{

    //ensure local_allocator and prev_insn are valid
    if (local_allocator == NULL) {
        fprintf(stderr, "ERROR: spill called with NULL local_allocator (pr=%d, vr=%d)\n", pr, name[pr]);
    }
    if (prev_insn == NULL) {
        fprintf(stderr, "ERROR: spill called with NULL prev_insn (pr=%d, vr=%d)\n", pr, name[pr]);
    }

    int vr = name[pr];  
    if (vr == -1) {
        return;
    }

    int bp_offset = insert_spill(pr, prev_insn, local_allocator);

    offset[vr] = bp_offset;

    name[pr] = -1;
}


void allocate_registers(InsnList* list, int num_physical_registers)
{

    //allows us to use global PHYSICAL_REG_COUNT
    if(num_physical_registers == 0)
    {
        fprintf(stderr, "ERROR: allocate_registers called with 0 physical registers\n");
        return;
    }
    PHYSICAL_REG_COUNT = num_physical_registers;

    if (!list)
        return;

    //initialize data structures
    init_allocator();

    prev_insn = NULL;
    local_allocator = NULL;

    int prologue_stage = 0;

    FOR_EACH(ILOCInsn*, insn, list)
    {
        current_instruction = insn;

        //prologue detection for setting local_allocator and prev_insn
        //checking for operations that match the function prologue pattern
        if (insn->form == LABEL &&
            (prev_insn == NULL || prev_insn->form == RETURN))
        {
            prologue_stage = 1;   
            local_allocator = NULL;
            prev_insn = insn;
            continue;
        }
        if (prologue_stage == 1 && insn->form == PUSH) {
            prologue_stage = 2;  
            prev_insn = insn;
            continue;
        }

        if (prologue_stage == 2 && insn->form == I2I) {
            prologue_stage = 3;     
            prev_insn = insn;
            continue;
        }

        if (prologue_stage == 3 && insn->form == ADD_I) {
            local_allocator = insn; 
            prologue_stage = 0;    
            prev_insn = insn;
            continue;
        }

        //Handle read registers
        ILOCInsn* read_registers = ILOCInsn_get_read_registers(insn);
        for (int i = 0; i < 3; i++) {
            if (read_registers->op[i].type == VIRTUAL_REG) {

                int vr = read_registers->op[i].id;
                int pr = ensure(vr);    

                replace_register(vr, pr, insn);

                if (dist(vr) == INFINITY)
                    name[pr] = -1;
            }
        }
        ILOCInsn_free(read_registers);

        //Handle write register
        Operand write_reg = ILOCInsn_get_write_register(insn);
        if (write_reg.type == VIRTUAL_REG) {
            int vr = write_reg.id;
            int pr = allocate(vr);
            replace_register(vr, pr, insn);
        }

        //Spill live registers at function calls
        if (insn->form == CALL) {
            for (int pr = 0; pr < PHYSICAL_REG_COUNT; pr++) {
                if (name[pr] != -1) {
                    spill(pr);  
                }
            }
        }

        prev_insn = insn;
    }
}



