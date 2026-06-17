/**
 * @file p2-parser.c
 * @brief Compiler phase 2: parser
 */

/**
 * AI Statement:
 *
 * AI was used for-
 *       producing edge cases for tests
 *       ensuring that my expression function structure adheres to decaf's precedence description
 *       primary parsing in expressions
 *       debuging incorrect recursive calls in my expression functions
 *       finding memory leaks
 *       removing double escapes from strings
 **/
#include "p2-parser.h"

/*
 * helper functions
 */

/**
 * @brief Look up the source line of the next token in the queue.
 *
 * @param input Token queue to examine
 * @returns Source line
 */
int get_next_token_line (TokenQueue* input)
{
    if (TokenQueue_is_empty(input)) {
        Error_throw_printf("Unexpected end of input\n");
    }
    return TokenQueue_peek(input)->line;
}

/**
 * @brief Check next token for a particular type and text and discard it
 *
 * Throws an error if there are no more tokens or if the next token in the
 * queue does not match the given type or text.
 *
 * 
 * @param input Token queue to modify
 * @param type Expected type of next token
 * @param text Expected text of next token
 */
void match_and_discard_next_token (TokenQueue* input, TokenType type, const char* text)
{
    if (TokenQueue_is_empty(input)) {
        Error_throw_printf("Unexpected end of input (expected \'%s\')\n", text);
    }
    Token* token = TokenQueue_remove(input);
    if (token->type != type || !token_str_eq(token->text, text)) {
        Error_throw_printf("Expected \'%s\' but found '%s' on line %d\n",
                           text, token->text, get_next_token_line(input));
    }
    Token_free(token);
}

/**
 * @brief Remove next token from the queue
 *
 * Throws an error if there are no more tokens.
 *
 * @param input Token queue to modify
 */
void discard_next_token (TokenQueue* input)
{
    if (TokenQueue_is_empty(input)) {
        Error_throw_printf("Unexpected end of input\n");
    }
    Token_free(TokenQueue_remove(input));
}

/**
 * @brief Look ahead at the type of the next token
 *
 * @param input Token queue to examine
 * @param type Expected type of next token
 * @returns True if the next token is of the expected type, false if not
 */
bool check_next_token_type (TokenQueue* input, TokenType type)
{
    if (TokenQueue_is_empty(input)) {
        return false;
    }
    Token* token = TokenQueue_peek(input);
    return (token->type == type);
}

/**
 * @brief Look ahead at the type and text of the next token
 *
 * @param input Token queue to examine
 * @param type Expected type of next token
 * @param text Expected text of next token
 * @returns True if the next token is of the expected type and text, false if not
 */
bool check_next_token (TokenQueue* input, TokenType type, const char* text)
{
    if (TokenQueue_is_empty(input)) {
        return false;
    }
    Token* token = TokenQueue_peek(input);
    return (token->type == type) && (token_str_eq(token->text, text));
}

/**
 * @brief Parse and return a Decaf type
 *
 * @param input Token queue to modify
 * @returns Parsed type (it is also removed from the queue)
 */
DecafType parse_type (TokenQueue* input)
{
    if (TokenQueue_is_empty(input)) {
        Error_throw_printf("Unexpected end of input\n");
    }
    Token* token = TokenQueue_remove(input);
    if (token->type != KEY) {
        Error_throw_printf("Invalid type '%s' on line %d\n", token->text, get_next_token_line(input));
    }
    DecafType t = VOID;
    if (token_str_eq("int", token->text)) {
        t = INT;
    } else if (token_str_eq("bool", token->text)) {
        t = BOOL;
    } else if (token_str_eq("void", token->text)) {
        t = VOID;
    } else {
        Error_throw_printf("Invalid type '%s' on line %d\n", token->text, get_next_token_line(input));
    }
    Token_free(token);
    return t;
}

/**
 * @brief Parse and return a Decaf identifier
 *
 * @param input Token queue to modify
 * @param buffer String buffer for parsed identifier (should be at least
 * @c MAX_TOKEN_LEN characters long)
 */
void parse_id (TokenQueue* input, char* buffer)
{
    if (TokenQueue_is_empty(input)) {
        Error_throw_printf("Unexpected end of input (expected identifier)\n");
    }
    Token* token = TokenQueue_remove(input);
    if (token->type != ID) {
        Error_throw_printf("Invalid ID '%s' on line %d\n", token->text, get_next_token_line(input));
    }
    snprintf(buffer, MAX_ID_LEN, "%s", token->text);
    Token_free(token);
}


/*
 * helpers
 */
bool convert_bool_token(TokenQueue* input)
{
    Token* t = TokenQueue_remove(input);
    bool result = token_str_eq(t->text, "true");
    Token_free(t);  // free after using text
    return result;
}

/*
 * Strings double quotes off of STRLIT tokens
 */
char* convert_string_token(TokenQueue* input)
{
    Token* string_token = TokenQueue_remove(input);
    int len = strlen(string_token->text);
    char* copy = malloc(len - 1);
    strncpy(copy, string_token->text + 1, len - 2);
    copy[len - 2] = '\0';
    Token_free(string_token);
    return copy;

}

/*
 * Ensures that escaped characters in strings are not double escaped
 */
char* unescape_string(const char* input)
{
    int input_len = strlen(input);
    char* result = malloc(input_len + 1);
    char* result_ptr = result;

    for (const char* read_ptr = input; *read_ptr; ++read_ptr) {
        if (*read_ptr == '\\' && *(read_ptr + 1)) {
            switch (*(read_ptr + 1)) {
                case 'n':
                    *result_ptr++ = '\n';
                    break;
                case 't':
                    *result_ptr++ = '\t';
                    break;
                case '\\':
                    *result_ptr++ = '\\';
                    break;
                case '"':
                    *result_ptr++ = '"';
                    break;
                default:
                    *result_ptr++ = *(read_ptr + 1);
                    break;
            }
            read_ptr++;
        } else {
            *result_ptr++ = *read_ptr;
        }
    }
    *result_ptr = '\0';
    return result;
}

/*
 * Convert a DECLIT or HEXLIT into the proper base number
 */
int convert_num_token(TokenQueue* input)
{
    int base = check_next_token_type(input, HEXLIT) ? 16 : 10;
    Token* t = TokenQueue_remove(input);
    int value = strtol(t->text, NULL, base);
    Token_free(t);  // free after using text
    return value;
}


/**========================================================================================================**/
//                            Recursive function structure for expression precedence
//                            Functions are listed top-down in terms of operator precedence
//                            In practice, they are called bottom up recursively
/**========================================================================================================**/

/*
 * Parses all primary values
 * Checks for basic values first: DECLIT, HEXLIT, KEY, STRLIT
 * Checks for IDs next and determines if it is an attempted function call, array, or regular location
 */
ASTNode* parse_primary(TokenQueue* input)
{
    if(check_next_token_type(input, DECLIT) || check_next_token_type(input, HEXLIT)) {
        int line = TokenQueue_peek(input)->line;
        int tok = convert_num_token(input);
        return LiteralNode_new_int(tok,line);
    } else if(check_next_token_type(input, KEY)) {
        Token* key_tok = TokenQueue_remove(input);
        ASTNode* node = NULL;

        if(strncmp(key_tok->text, "true", strlen("true")) == 0 ||
                strncmp(key_tok->text, "false", strlen("false")) == 0) {
            bool tok = token_str_eq(key_tok->text, "true");
            node = LiteralNode_new_bool(tok, key_tok->line);
        } else {
            Error_throw_printf("Invalid keyword in expression: %s, on line: %d\n", key_tok->text,key_tok->line);
        }

        free(key_tok);  // free Token struct, keep key_tok->text valid in AST
        return node;
    } else if (check_next_token_type(input, STRLIT)) {
        int line = TokenQueue_peek(input)->line;
        char* tok = convert_string_token(input);           // raw token, e.g., "ab\\nc"
        char* unescaped = unescape_string(tok);            // turn "\n" into actual newline
        free(tok);
        ASTNode* node = LiteralNode_new_string(unescaped, line);
        free(unescaped);                                   // safe, node copied string internally
        return node;
    } else if(check_next_token_type(input, ID)) {
        Token* id_tok = TokenQueue_remove(input);
        ASTNode* node = NULL;

        if(check_next_token(input, SYM, "[")) { // array
            match_and_discard_next_token(input, SYM, "[");
            ASTNode* expr = parse_expr(input);
            match_and_discard_next_token(input, SYM, "]");
            node = LocationNode_new(id_tok->text, expr, id_tok->line);
        } else if(check_next_token(input, SYM, "(")) { // function call
            match_and_discard_next_token(input, SYM, "(");
            NodeList* func_args = NodeList_new();
            while(!check_next_token(input, SYM, ")") && !TokenQueue_is_empty(input)) {
                NodeList_add(func_args, parse_expr(input));
                if(check_next_token(input, SYM, ",")) {
                    match_and_discard_next_token(input, SYM, ",");
                }
            }
            match_and_discard_next_token(input, SYM, ")");
            node = FuncCallNode_new(id_tok->text, func_args, id_tok->line);
        } else {
            node = LocationNode_new(id_tok->text, NULL, id_tok->line);
        }

        free(id_tok);  // free Token struct, keep text valid in AST
        return node;
    } else if(check_next_token(input, SYM, "(")) {
        match_and_discard_next_token(input, SYM, "(");
        ASTNode* expr = parse_expr(input);
        match_and_discard_next_token(input, SYM, ")");
        return expr;
    } else {
        if(TokenQueue_is_empty(input)) {
            Error_throw_printf("TokenQueue was empty when parsing an expression!\n");
        } else {
            Token* token = TokenQueue_remove(input);
            Error_throw_printf("Invalid token in primary expression: %s, on line: %d\n", token->text,
                               token->line);
            free(token);
        }
        return NULL; // just to satisfy compiler
    }
}

/*
 * Parse urnary operators
 * Calls parse_primary
 */
ASTNode* parse_unary(TokenQueue* input)
{
    int line = TokenQueue_peek(input)->line;

    if(check_next_token(input, SYM, "!")) {
        discard_next_token(input);
        ASTNode* child = parse_primary(input);
        return UnaryOpNode_new(NOTOP, child, line);
    } else if(check_next_token(input, SYM, "-")) {
        discard_next_token(input);
        ASTNode* child = parse_primary(input);
        return UnaryOpNode_new(NEGOP, child, line);
    }

    return parse_primary(input);
}

/*
 * Parse operators: *, /, %
 * Calls parse_unary
 */
ASTNode* parse_mult_div_mod(TokenQueue* input)
{
    ASTNode* left_expr = parse_unary(input);

    while(check_next_token(input, SYM, "*") ||
            check_next_token(input, SYM, "/") ||
            check_next_token(input, SYM, "%")) {
        BinaryOpType type = MULOP;
        if(check_next_token(input, SYM, "/")) {
            type = DIVOP;
        } else if(check_next_token(input, SYM, "%")) {
            type = MODOP;
        }

        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);
        ASTNode* right_expr = parse_unary(input);

        ASTNode* new_left = BinaryOpNode_new(type, left_expr, right_expr, line);

        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse Operators: +,-
 * Calls parse_mult_div_mod
 */
ASTNode* parse_add_or_sub(TokenQueue* input)
{
    ASTNode* left_expr = parse_mult_div_mod(input);

    while(check_next_token(input, SYM, "-") || check_next_token(input, SYM, "+")) {
        BinaryOpType type = SUBOP;
        if(check_next_token(input, SYM, "+")) {
            type = ADDOP;
        }

        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);
        ASTNode* right_expr = parse_mult_div_mod(input);
        ASTNode* new_left = BinaryOpNode_new(type, left_expr, right_expr, line);
        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse ordinal operators
 * Calls parse_add_or_sub
 */
ASTNode* parse_ordinal(TokenQueue* input)
{
    ASTNode* left_expr = parse_add_or_sub(input);

    while(check_next_token(input, SYM, "<") || check_next_token(input, SYM, "<=") ||
            check_next_token(input, SYM, ">") || check_next_token(input, SYM, ">=")) {
        BinaryOpType type = LTOP;
        if(check_next_token(input, SYM, "<=")) {
            type = LEOP;
        } else if(check_next_token(input, SYM, ">")) {
            type = GTOP;
        } else if(check_next_token(input, SYM, ">=")) {
            type = GEOP;
        }

        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);
        ASTNode* right_expr = parse_add_or_sub(input);

        ASTNode* new_left = BinaryOpNode_new(type, left_expr, right_expr, line);
        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse operators: ==,!=
 * Calls parse_ordinal
 */
ASTNode* parse_equality(TokenQueue* input)
{
    ASTNode* left_expr = parse_ordinal(input);

    while(check_next_token(input, SYM, "==") || check_next_token(input, SYM, "!=")) {
        BinaryOpType type = EQOP;
        if(check_next_token(input, SYM, "!=")) {
            type = NEQOP;
        }

        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);
        ASTNode* right_expr = parse_ordinal(input);

        ASTNode* new_left = BinaryOpNode_new(type, left_expr, right_expr, line);
        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse &&
 * Calls parse_equality
 */
ASTNode* parse_and(TokenQueue* input)
{
    ASTNode* left_expr = parse_equality(input);

    while(check_next_token(input, SYM, "&&")) {
        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);
        ASTNode* right_expr = parse_equality(input);
        ASTNode* new_left = BinaryOpNode_new(ANDOP, left_expr, right_expr, line);
        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse ||
 * Calls parse_and
 */
ASTNode* parse_or(TokenQueue* input)
{
    ASTNode* left_expr = parse_and(input);

    while(check_next_token(input, SYM, "||")) {
        int line = TokenQueue_peek(input)->line;
        discard_next_token(input);                     // consume '||'
        ASTNode* right_expr = parse_and(input);       // parse right-hand side

        ASTNode* new_left = BinaryOpNode_new(OROP, left_expr, right_expr, line);
        left_expr = new_left;
    }

    return left_expr;
}

/*
 * Parse an expression
 */
ASTNode* parse_expr(TokenQueue* input)
{
    return parse_or(input);
}

/**========================================================================================================**/

/*
 * node-level parsing functions
 */

ASTNode* parse_return(TokenQueue* input)
{
    int line = TokenQueue_peek(input)->line;
    discard_next_token(input);
    ASTNode* value = NULL;

    //if returning a value, parse the expression
    if(!check_next_token(input,SYM,";") && !TokenQueue_is_empty(input)) {
        value = parse_expr(input);
    }
    match_and_discard_next_token(input,SYM,";");

    return ReturnNode_new(value,line);
}

ASTNode* parse_assignment(TokenQueue* input)
{
    int line = TokenQueue_peek(input)->line;
    char location_buffer[MAX_TOKEN_LEN];
    parse_id(input, location_buffer);

    //array location check
    ASTNode* index = NULL;
    if(check_next_token(input,SYM,"[")) {
        match_and_discard_next_token(input,SYM,"[");
        index = parse_expr(input);
        match_and_discard_next_token(input,SYM,"]");
    }


    ASTNode* location = LocationNode_new(location_buffer, index, line);

    match_and_discard_next_token(input,SYM,"=");

    //parse expression following assignment operator
    ASTNode* value = parse_expr(input);

    match_and_discard_next_token(input,SYM,";");

    ASTNode* assignment_node = AssignmentNode_new(location, value, line);

    return assignment_node;
}

ASTNode* parse_break_or_continue(TokenQueue* input)
{

    int line = TokenQueue_peek(input)->line;
    discard_next_token(input);
    match_and_discard_next_token(input,SYM,";");
    return BreakNode_new(line);
}

ASTNode* parse_vardecl(TokenQueue* input)
{
    char buffer[MAX_TOKEN_LEN];
    int line = TokenQueue_peek(input)->line;
    DecafType type = parse_type(input);
    bool is_array = false;
    int array_len = 1;

    parse_id(input, buffer);

    // handle arrays
    if (check_next_token(input, SYM, "[")) {
        match_and_discard_next_token(input, SYM, "[");
        if (check_next_token_type(input, DECLIT)) {
            array_len = convert_num_token(input);
        }
        match_and_discard_next_token(input, SYM, "]");
        is_array = true;
    }

    match_and_discard_next_token(input, SYM, ";");

    ASTNode* newNode = VarDeclNode_new(buffer, type, is_array, array_len, line);
    return newNode;
}

void parse_block(ASTNode* body, TokenQueue* input)
{
    if (check_next_token(input, SYM, "}") || TokenQueue_is_empty(input)) {
        return;
    }

    ASTNode* stmt = NULL;
    int line = TokenQueue_peek(input)->line;

    // variable declaration
    if (check_next_token(input, KEY, "int") ||
            check_next_token(input, KEY, "void") ||
            check_next_token(input, KEY, "bool")) {

        //variables can only be declared at the top of a function
        if (!NodeList_is_empty(body->block.statements)) {
            Error_throw_printf("Variable declared after statements on line: %d\n",line);
        }
        stmt = parse_vardecl(input);
        stmt->source_line = line;
        NodeList_add(body->block.variables, stmt);
    }

    // return
    else if (check_next_token(input, KEY, "return")) {
        stmt = parse_return(input);
        stmt->source_line = line;
        NodeList_add(body->block.statements, stmt);
    }

    // break / continue
    else if (check_next_token(input, KEY, "break") || check_next_token(input, KEY, "continue")) {

        stmt = parse_break_or_continue(input);
        stmt->source_line = line;
        NodeList_add(body->block.statements, stmt);
    }

    // assignment
    else if (check_next_token_type(input, ID)) {
        stmt = parse_assignment(input);
        stmt->source_line = line;
        NodeList_add(body->block.statements, stmt);
    }

    // while loop
    else if (check_next_token(input, KEY, "while")) {

        //while expression
        discard_next_token(input);
        match_and_discard_next_token(input, SYM, "(");
        ASTNode* while_expr = parse_expr(input);
        match_and_discard_next_token(input, SYM, ")");

        //while body
        NodeList* stmts = NodeList_new();
        NodeList* vars = NodeList_new();
        int body_line = TokenQueue_peek(input)->line;
        ASTNode* while_body = BlockNode_new(vars, stmts, body_line);
        match_and_discard_next_token(input, SYM, "{");

        //recursive call becuase while_body is a Block
        parse_block(while_body, input);
        match_and_discard_next_token(input, SYM, "}");
        stmt = WhileLoopNode_new(while_expr, while_body, line);
        NodeList_add(body->block.statements, stmt);
    }

    //conditionals
    else if (check_next_token(input, KEY, "if")) {
        discard_next_token(input);
        match_and_discard_next_token(input, SYM, "(");
        ASTNode* if_expr = parse_expr(input);
        match_and_discard_next_token(input, SYM, ")");

        NodeList* if_stmts = NodeList_new();
        NodeList* if_vars = NodeList_new();
        ASTNode* if_body = BlockNode_new(if_vars, if_stmts, line);

        //Null for leak prevention
        ASTNode* else_body = NULL;

        //parse if block
        match_and_discard_next_token(input, SYM, "{");
        parse_block(if_body, input);
        match_and_discard_next_token(input, SYM, "}");

        //else?
        if (check_next_token(input, KEY, "else")) {

            //make NodeLists and initialize else_body because an else exists
            NodeList* else_stmts = NodeList_new();
            NodeList* else_vars = NodeList_new();
            int else_line = TokenQueue_peek(input)->line;
            else_body = BlockNode_new(else_vars, else_stmts, else_line);

            //parse else block
            discard_next_token(input);
            match_and_discard_next_token(input, SYM, "{");
            parse_block(else_body, input);
            match_and_discard_next_token(input, SYM, "}");
        }
        stmt = ConditionalNode_new(if_expr, if_body, else_body, line);
        NodeList_add(body->block.statements, stmt);
    }
    //Invalid statement
    else {
        Token* tok = TokenQueue_remove(input);
        char* text = tok->text;
        int inv_line = tok->line;
        free(tok);
        Error_throw_printf("Unexpected token in block statements %s, on line: %d\n", text,inv_line);
    }

    parse_block(body, input);  // recursive call
}

void parse_params(ParameterList* param_list, TokenQueue* input)
{
    // base case: stop at ')'
    if (check_next_token(input, SYM, ")") || TokenQueue_is_empty(input)) {
        return;
    }

    // parse a single parameter
    if (check_next_token(input, KEY, "int") ||
            check_next_token(input, KEY, "bool") ||
            check_next_token(input, KEY, "void")) {

        char buffer[MAX_TOKEN_LEN];
        DecafType type = parse_type(input);
        parse_id(input, buffer);

        //create new parameter, copy name, and assign type, set next as NULL
        Parameter* param = calloc(1, sizeof(Parameter));
        strncpy(param->name, buffer, MAX_ID_LEN - 1);
        param->name[MAX_ID_LEN - 1] = '\0';
        param->type = type;
        param->next = NULL;

        ParameterList_add(param_list, param);

        if (check_next_token(input, SYM, ",")) {
            int line = TokenQueue_peek(input)->line;
            match_and_discard_next_token(input, SYM, ",");

            // make sure there is a valid type after the comma
            if (!(check_next_token(input, KEY, "int") ||
                    check_next_token(input, KEY, "bool") ||
                    check_next_token(input, KEY, "void"))) {

                // free param_list before error to avoid leak
                ParameterList_free(param_list);
                Error_throw_printf("Trailing comma in parameter list on line: %d\n",line);
            }
        }
    } else {
        int line = TokenQueue_peek(input)->line;
        ParameterList_free(param_list);
        Error_throw_printf("Invalid parameter value on line: %d\n",line);
    }

    // recursive call for the next parameter
    parse_params(param_list, input);
}

ASTNode * parse_funcdecl(TokenQueue* input)
{
    char name_buffer[MAX_TOKEN_LEN];
    ParameterList* params = ParameterList_new();

    int line = TokenQueue_peek(input)->line;
    DecafType type = parse_type(input);
    parse_id(input, name_buffer);

    // Parameter list
    match_and_discard_next_token(input, SYM, "(");
    parse_params(params, input);
    match_and_discard_next_token(input, SYM, ")");

    // Function body block
    int block_line  = TokenQueue_peek(input)->line;
    match_and_discard_next_token(input, SYM, "{");
    NodeList* vars = NodeList_new();
    NodeList* stmts = NodeList_new();
    ASTNode* body = BlockNode_new(vars, stmts, block_line);
    parse_block(body, input);
    match_and_discard_next_token(input, SYM, "}");

    ASTNode* newNode = FuncDeclNode_new(name_buffer, type, params, body, line);
    return newNode;
}

ASTNode* parse_program(TokenQueue* input)
{
    NodeList* vars = NodeList_new();
    NodeList* funcs = NodeList_new();
    ASTNode* program_node = NULL;

    while (!TokenQueue_is_empty(input)) {
        if (check_next_token(input, KEY, "def")) {
            discard_next_token(input);
            ASTNode* func = parse_funcdecl(input);
            NodeList_add(funcs, func);
        } else {
            ASTNode* var = parse_vardecl(input);
            NodeList_add(vars, var);
        }
    }

    program_node = ProgramNode_new(vars, funcs);
    return program_node;
}

ASTNode* parse (TokenQueue* input)
{
    if(!input) {
        Error_throw_printf("TokenQueue was NULL!");
    }
    return parse_program(input);
}

