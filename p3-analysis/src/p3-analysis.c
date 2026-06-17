/**
 * @file p3-analysis.c
 * @brief Compiler phase 3: static analysis
 */
#include "p3-analysis.h"

/**
 * AI Statement:
 *              -Copilot was used to generate code as I typed
 *              -AI was used to help debug errors regarding variable scopes
 *              -AI was used to help debug errors regarding type checking
 *              -AI was used to aid in writing the test suite, particularly with finding edge cases
 *              -AI was used to aid in checking for memory leaks 
 */             

 /**
  * Function Signatures
  */
void AnalysisVisitor_infer_literal(NodeVisitor*, ASTNode*);
void AnalysisVisitor_check_binaryop(NodeVisitor*, ASTNode*);
void Analysis_Visitor_enter_while(NodeVisitor*, ASTNode*);
void Analysis_Visitor_exit_while(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_condition(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_break_and_continue(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_assignment(NodeVisitor*, ASTNode*);
void Analysis_Visitor_enter_funcdecl(NodeVisitor*, ASTNode*);
void Analysis_Visitor_exit_funcdecl(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_return_type(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_funccall(NodeVisitor*, ASTNode*);
void AnalysisVisitor_check_unaryop(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_vardecl(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_location(NodeVisitor*, ASTNode*);
void Analysis_Visitor_check_main(NodeVisitor*, ASTNode*);
/**
 * @brief State/data for static analysis visitor
 */
typedef struct AnalysisData
{
    /**
     * @brief List of errors detected
     */
    ErrorList* errors;

    /* BOILERPLATE: TODO: add any new desired state information (and clean it up in AnalysisData_free) */
    int loop_depth;
    ASTNode* current_function;
} AnalysisData;

/**
 * @brief Allocate memory for analysis data
 * 
 * @returns Pointer to allocated structure
 */
AnalysisData* AnalysisData_new (void)
{
    AnalysisData* data = (AnalysisData*)calloc(1, sizeof(AnalysisData));
    CHECK_MALLOC_PTR(data);
    data->errors = ErrorList_new();
    return data;
}

/**
 * @brief Deallocate memory for analysis data
 * 
 * @param data Pointer to the structure to be deallocated
 */
void AnalysisData_free (AnalysisData* data)
{
    /* free everything in data that is allocated on the heap except the error
     * list; it needs to be returned after the analysis is complete */

    /* free "data" itself */
    free(data);
}

/**
 * @brief Macro for more convenient access to the data inside a @ref AnalysisVisitor
 * data structure
 */
#define DATA ((AnalysisData*)visitor->data)

/**
 * @brief Macro for more convenient access to the error list inside a
 * @ref AnalysisVisitor data structure
 */
#define ERROR_LIST (((AnalysisData*)visitor->data)->errors)

/**
 * @brief Wrapper for @ref lookup_symbol that reports an error if the symbol isn't found
 * 
 * @param visitor Visitor with the error list for reporting
 * @param node AST node to begin the search at
 * @param name Name of symbol to find
 * @returns The @ref Symbol if found, otherwise @c NULL
 */
Symbol* lookup_symbol_with_reporting(NodeVisitor* visitor, ASTNode* node, const char* name)
{
    Symbol* symbol = lookup_symbol(node, name);
    if (symbol == NULL) {
        ErrorList_printf(ERROR_LIST, "Symbol '%s' undefined on line %d", name, node->source_line);
    }
    return symbol;
}

/**
 * @brief Macro for shorter storing of the inferred @c type attribute
 */
#define SET_INFERRED_TYPE(T) ASTNode_set_printable_attribute(node, "type", (void*)(T), \
                                 type_attr_print, dummy_free)

/**
 * @brief Macro for shorter retrieval of the inferred @c type attribute
 */
#define GET_INFERRED_TYPE(N) (DecafType)(long)ASTNode_get_attribute(N, "type")

void Analysis_Visitor_check_vardecl(NodeVisitor* visitor, ASTNode* node)
{

    //Check for array in local scope
    ASTNode* parent = (ASTNode*)ASTNode_get_attribute(node, "parent");
    if (node->vardecl.is_array && parent != NULL && parent->type != PROGRAM) {
        ErrorList_printf(ERROR_LIST,
            "Array '%s' declared in local scope on line %d (arrays may only be global)",
            node->vardecl.name, node->source_line);
    }

    //Check for duplicate variable in same scope
    if (parent != NULL) {
        
        //list of variables in current/parent scope
        NodeList* vars = NULL;

        if (parent->type == PROGRAM) {
            vars = parent->program.variables;
        } else if (parent->type == BLOCK) {
            vars = parent->block.variables;
        }

        if (vars && vars->head) {
            int seen_before = 0;

            //iterate through variables in current scope
            for (ASTNode* v = vars->head; v != NULL; v = v->next) {
                if (v->type == VARDECL &&
                    strncmp(v->vardecl.name, node->vardecl.name, strlen(v->vardecl.name)) == 0)
                {
                    if (v == node) {

                        //error if duplicate is found
                        if (seen_before) {
                            ErrorList_printf(ERROR_LIST,
                                "Duplicate variable '%s' declared in same scope on line %d",
                                node->vardecl.name, node->source_line);
                        }
                        break; 
                    } else {
                        seen_before = 1;
                    }
                }
            }
        }
    }

    //Check for void type or non-positive array length
    if(node->vardecl.type == VOID)
    {
        ErrorList_printf(ERROR_LIST, "Void variable '%s' on line %d", node->vardecl.name, node->source_line);
    }
    if(node->vardecl.is_array && node->vardecl.array_length <= 0)
    {
        ErrorList_printf(ERROR_LIST, "Array variable '%s' with non-positive length on line %d", node->vardecl.name, node->source_line);
    }
}

void Analysis_Visitor_check_location(NodeVisitor* visitor, ASTNode* node)
{
    //get location symbol
    Symbol* sym = lookup_symbol(node, node->location.name);
    if (sym == NULL)
    {
        ErrorList_printf(ERROR_LIST,
            "Symbol '%s' undefined on line %d",
            node->location.name, node->source_line);
        SET_INFERRED_TYPE(UNKNOWN);
        return;
    }

    //validate array vs non-array usage
    if ((sym->symbol_type == ARRAY_SYMBOL) && node->location.index == NULL) {
    ErrorList_printf(ERROR_LIST, "Type error: array '%s' used without index on line %d", node->location.name, node->source_line);
    }
    else if (((!sym->symbol_type) == ARRAY_SYMBOL) && node->location.index != NULL) {
        ErrorList_printf(ERROR_LIST, "Type error: variable '%s' used with array index on line %d", node->location.name, node->source_line);
    }

    //validate index type if array
    if (node->location.index != NULL) {
        DecafType index_type = GET_INFERRED_TYPE(node->location.index);
        if (index_type != INT) {
            ErrorList_printf(ERROR_LIST, "Type error: array index for '%s' must be integer (found %s) on line %d",
                            node->location.name, DecafType_to_string(index_type), node->source_line);
        }
    }

    // Set inferred type even if valid
    SET_INFERRED_TYPE(sym->type);
}

void Analysis_Visitor_check_main(NodeVisitor* visitor, ASTNode* node)
{
    bool found_main = false;

    //loop through all program functions to find 'main'
    FOR_EACH(ASTNode*, func, node->program.functions) {
        if (strcmp(func->funcdecl.name, "main") == 0) {
            found_main = true;

            if (func->funcdecl.return_type != INT ||
                !ParameterList_is_empty(func->funcdecl.parameters)) {
                ErrorList_printf(ERROR_LIST,
                    "'main' function must have return type int and no parameters");
            }
        }
    }
    if (!found_main) {
        ErrorList_printf(ERROR_LIST, "Program does not contain a 'main' function");
    }

}
 
void AnalysisVisitor_infer_literal (NodeVisitor* visitor, ASTNode* node)
{
    // Infer type for literal values
    SET_INFERRED_TYPE(node->literal.type);
}

void AnalysisVisitor_check_binaryop(NodeVisitor* visitor, ASTNode* node)
{

    DecafType left_type = GET_INFERRED_TYPE(node->binaryop.left);
    DecafType right_type = GET_INFERRED_TYPE(node->binaryop.right);
    DecafType result_type = UNKNOWN;
    switch (node->binaryop.operator)
    {
        /* Arithmetic and relational operators */
        case ADDOP: case SUBOP: case MULOP: case DIVOP: case MODOP:
            if (left_type != INT || right_type != INT) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: binary operator %s requires integer operands "
                    "(found %s and %s) on line %d",
                    BinaryOpToString(node->binaryop.operator),
                    DecafType_to_string(left_type),
                    DecafType_to_string(right_type),
                    node->source_line);
            }
            result_type = INT;
            break;

        case LTOP: case LEOP: case GEOP: case GTOP:
            if (left_type != INT || right_type != INT) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: binary operator %s requires integer operands "
                    "(found %s and %s) on line %d",
                    BinaryOpToString(node->binaryop.operator),
                    DecafType_to_string(left_type),
                    DecafType_to_string(right_type),
                    node->source_line);
            }
            result_type = BOOL;
            break;

        /* Logical operators */
        case OROP: case ANDOP:
            if (left_type != BOOL || right_type != BOOL) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: binary operator %s requires boolean operands "
                    "(found %s and %s) on line %d",
                    BinaryOpToString(node->binaryop.operator),
                    DecafType_to_string(left_type),
                    DecafType_to_string(right_type),
                    node->source_line);
            }
            result_type = BOOL;
            break;

        /* Equality operators */
        case EQOP: case NEQOP:
            if (left_type != right_type) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: binary operator %s requires matching operands "
                    "(found %s and %s) on line %d",
                    (node->binaryop.operator == EQOP ? "==" : "!="),
                    DecafType_to_string(left_type),
                    DecafType_to_string(right_type),
                    node->source_line);
            }
            result_type = BOOL;
            break;
    }
    SET_INFERRED_TYPE(result_type);
}

void Analysis_Visitor_enter_while(NodeVisitor* visitor, ASTNode* node)
{
    //Increment loop depth to help keep track of break/continue validity
    ((AnalysisData*)visitor->data)->loop_depth++;
}

void Analysis_Visitor_exit_while(NodeVisitor* visitor, ASTNode* node)
{

    //Validate that condition is boolean
    DecafType cond_type = GET_INFERRED_TYPE(node->whileloop.condition);
    if (cond_type != BOOL) {
        ErrorList_printf(ERROR_LIST,
            "Type error: condition expression must be boolean (found %s) on line %d",
            DecafType_to_string(cond_type), node->source_line);
    }

    //Decrement loop depth after exiting loop
    ((AnalysisData*)visitor->data)->loop_depth--;
}

void Analysis_Visitor_check_break_and_continue(NodeVisitor* visitor, ASTNode* node)
{
    //Confirms that break or continue is within a loop
    AnalysisData* data = (AnalysisData*)visitor->data;
    if (data->loop_depth == 0) {
        ErrorList_printf(data->errors,
            "'break' or 'continue' not within loop on line %d",
            node->source_line);
    }
}

void Analysis_Visitor_check_assignment(NodeVisitor* visitor, ASTNode* node)
{
    //Lookup symbol for location
    Symbol* sym = lookup_symbol(node->assignment.location,
                                node->assignment.location->location.name);
    if (sym == NULL) {
        ErrorList_printf(ERROR_LIST,
            "Symbol '%s' undefined on line %d",
            node->assignment.location->location.name,
            node->source_line);
        return;
    }

    //Get inferred types for both sides
    DecafType loc_type = sym->type;
    DecafType val_type = GET_INFERRED_TYPE(node->assignment.value);

    //Compare and report mismatch
    if (loc_type != val_type) {
        ErrorList_printf(ERROR_LIST,
            "Type error: cannot assign %s to %s on line %d",
            DecafType_to_string(val_type),
            DecafType_to_string(loc_type),
            node->source_line);
    }
}

void Analysis_Visitor_check_condition(NodeVisitor* visitor, ASTNode* node)
{
    //Validate that condition is boolean
    DecafType cond_type = GET_INFERRED_TYPE(node->conditional.condition);
    if (cond_type != BOOL) {
        ErrorList_printf(ERROR_LIST,
            "Type error: condition expression must be boolean (found %s) on line %d",
            DecafType_to_string(cond_type), node->source_line);
    }
}

void Analysis_Visitor_enter_funcdecl(NodeVisitor* visitor, ASTNode* node)
{

    // Find the parent Program node
    ASTNode* parent = (ASTNode*)ASTNode_get_attribute(node, "parent");
    while (parent != NULL && parent->type != PROGRAM) {
        parent = (ASTNode*)ASTNode_get_attribute(parent, "parent");
    }

    //Sanity check for parent existence
    if (parent == NULL) {
        ((AnalysisData*)visitor->data)->current_function = node;
        SET_INFERRED_TYPE(node->funcdecl.return_type);
        return;
    }

    //Check for duplicate functions in program.functions
    FOR_EACH(ASTNode*, func, parent->program.functions) {
        if (func == node) continue;
        if (strcmp(func->funcdecl.name, node->funcdecl.name) == 0) {
            ErrorList_printf(ERROR_LIST,
                "Duplicate function '%s' declared on line %d",
                node->funcdecl.name, node->source_line);
            break;
        }
    }

    //Set current function in analysis data
    ((AnalysisData*)visitor->data)->current_function = node;
    SET_INFERRED_TYPE(node->funcdecl.return_type);
}

void Analysis_Visitor_exit_funcdecl(NodeVisitor* visitor, ASTNode* node)
{

    if (node->funcdecl.return_type != VOID)
    {
        bool has_return = false;

        //Check for return statements in function body
        if (node->funcdecl.body != NULL &&
            node->funcdecl.body->block.statements != NULL)
        {
            ASTNode* stmt = node->funcdecl.body->block.statements->head;
            while (stmt != NULL)
            {
                if (stmt->type == RETURNSTMT)
                {
                    has_return = true;
                    break;
                }
                stmt = stmt->next;
            }
        }
        if (!has_return)
        {
            ErrorList_printf(ERROR_LIST,
                "Function '%s' declared return type %s but has no return statement (line %d)",
                node->funcdecl.name,
                DecafType_to_string(node->funcdecl.return_type),
                node->source_line);
        }
    }

    //Reset current function
    ((AnalysisData*)visitor->data)->current_function = NULL;
}

void Analysis_Visitor_check_return_type(NodeVisitor* visitor, ASTNode* node)
{

    //Ensure return statement is within a function
    if(((AnalysisData*)visitor->data)->current_function == NULL)
    {
        ErrorList_printf(ERROR_LIST, "Internal error: return statement outside of function on line %d", node->source_line);
        return;
    }

    //Compare return value type to function return type
    DecafType func_type = ((AnalysisData*)visitor->data)->current_function->funcdecl.return_type;
    DecafType ret_type = VOID;
    if(node->funcreturn.value != NULL)
    {
        if (node->funcreturn.value->type == LOCATION)
        {
            Symbol* sym = lookup_symbol(node->funcreturn.value, node->funcreturn.value->location.name);
            if (sym != NULL)
                ret_type = sym->type;
            else
                ret_type = UNKNOWN; 
        }
        else if(node->funcreturn.value->type == LITERAL)
        {
            ret_type = node->funcreturn.value->literal.type;
        }
        else if(node->funcreturn.value->type == BINARYOP || node->funcreturn.value->type == UNARYOP)
        {
            ret_type = GET_INFERRED_TYPE(node->funcreturn.value);
        }
    }
    if(func_type != ret_type && ret_type != UNKNOWN)
    {
        ErrorList_printf(ERROR_LIST, 
            "Type error: return type %s does not match function return type %s on line %d",
            DecafType_to_string(ret_type), 
            DecafType_to_string(func_type), 
            node->source_line);
    }
}

void Analysis_Visitor_check_funccall(NodeVisitor* visitor, ASTNode* node)
{
    //Lookup function symbol
    Symbol* sym = lookup_symbol(node, node->funccall.name);
    if (sym == NULL) {
        ErrorList_printf(ERROR_LIST,
            "Function '%s' is not defined on line %d",
            node->funccall.name, node->source_line);
        SET_INFERRED_TYPE(UNKNOWN);
        return;
    }
    if(sym->parameters->size != node->funccall.arguments->size)
    {
        ErrorList_printf(ERROR_LIST,
            "Function '%s' called with %d arguments but declared with %d parameters on line %d",
            node->funccall.name,
            node->funccall.arguments->size,
            sym->parameters->size,
            node->source_line);
    }
    else{
        ParameterList* params = sym->parameters;
        ASTNode* arg_node = node->funccall.arguments->head;


        for (Parameter* param = params->head;
            param != NULL && arg_node != NULL;
            param = param->next, arg_node = arg_node->next)
        {
            DecafType expected = param->type;
            DecafType actual   = GET_INFERRED_TYPE(arg_node);

            if (expected != actual) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: argument to function '%s' expected %s but found %s on line %d",
                    node->funccall.name,
                    DecafType_to_string(expected),
                    DecafType_to_string(actual),
                    node->source_line);
            }
        }

        SET_INFERRED_TYPE(sym->type);
    }
    
}

void AnalysisVisitor_check_unaryop(NodeVisitor* visitor, ASTNode* node)
{
    //Get inferred type for child
    DecafType child_type = GET_INFERRED_TYPE(node->unaryop.child);
    DecafType result_type = UNKNOWN;


    switch (node->unaryop.operator)
    {
        case NEGOP: 
            if (child_type != INT) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: unary '-' requires integer operand (found %s) on line %d",
                    DecafType_to_string(child_type),
                    node->source_line);
            }
            result_type = INT;
            break;

        case NOTOP: 
            if (child_type != BOOL) {
                ErrorList_printf(ERROR_LIST,
                    "Type error: unary '!' requires boolean operand (found %s) on line %d",
                    DecafType_to_string(child_type),
                    node->source_line);
            }
            result_type = BOOL;
            break;

        default:
            ErrorList_printf(ERROR_LIST,
                "Internal error: unknown unary operator on line %d", node->source_line);
            break;
    }

    // Set inferred type based on result type
    SET_INFERRED_TYPE(result_type);
}

ErrorList* analyze (ASTNode* tree)
{

    if (tree == NULL) {
        ErrorList* errors = ErrorList_new();
        ErrorList_printf(errors, "Internal error: NULL AST passed to analyze()");
        return errors;
    }
    /* allocate analysis structures */
    NodeVisitor* v = NodeVisitor_new();
    v->data = (void*)AnalysisData_new();
    v->dtor = (Destructor)AnalysisData_free;

    /* BOILERPLATE: TODO: register analysis callbacks */
    v->previsit_literal = AnalysisVisitor_infer_literal;

    //while loops and conditionals
    v->previsit_whileloop = Analysis_Visitor_enter_while;
    v->postvisit_whileloop = Analysis_Visitor_exit_while;
    v->postvisit_conditional = Analysis_Visitor_check_condition;

    //breaks and continues
    v->postvisit_break = Analysis_Visitor_check_break_and_continue;
    v->postvisit_continue = Analysis_Visitor_check_break_and_continue;

    //functions
    v->previsit_funcdecl = Analysis_Visitor_enter_funcdecl;
    v->postvisit_funcdecl = Analysis_Visitor_exit_funcdecl;
    v->postvisit_return = Analysis_Visitor_check_return_type;
    v->postvisit_funccall = Analysis_Visitor_check_funccall;

    //other checks
    v->postvisit_binaryop = AnalysisVisitor_check_binaryop;
    v->previsit_vardecl = Analysis_Visitor_check_vardecl;
    v->postvisit_location = Analysis_Visitor_check_location;
    v->postvisit_program = Analysis_Visitor_check_main;
    v->postvisit_assignment = Analysis_Visitor_check_assignment;
    v->postvisit_unaryop = AnalysisVisitor_check_unaryop;

    /* perform analysis, save error list, clean up, and return errors */
    NodeVisitor_traverse(v, tree);
    ErrorList* errors = ((AnalysisData*)v->data)->errors;
    ((AnalysisData*)v->data)->errors = NULL; 
    NodeVisitor_free(v);
    return errors;
}

