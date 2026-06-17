/**
 * @file public.c
 * @brief Public test cases (and location for new tests)
 *
 * This file provides a few basic sanity test cases and a location to add new
 * tests.
 */

#include "testsuite.h"

#ifndef SKIP_IN_DOXYGEN

TEST_1TOKEN (D_symbol,           "+",       SYM,    "+")
TEST_1TOKEN (D_single_digit,     "1",       DECLIT, "1")
TEST_1TOKEN (D_single_letter_id, "a",       ID,     "a")
TEST_1TOKEN (D_multi_letter_id,  "abc",     ID,     "abc")
TEST_INVALID(D_invalid_symbol,   "^")
TEST_INVALID(D_invalid_id,       "_true")
TEST_2TOKENS(D_multi_tokens,     "foo*", ID, "foo", SYM, "*")

TEST_1TOKEN (C_string,           "\"hi\"",  STRLIT, "\"hi\"")
TEST_1TOKEN (C_symbol,           "-",       SYM,    "-")
TEST_INVALID(C_invalid_symbol,   "@")
TEST_1TOKEN (C_hex,              "0xabcd",  HEXLIT, "0xabcd")
TEST_2TOKENS(C_multi_tokens,     "123 foo", DECLIT, "123", ID, "foo")

TEST_1TOKEN (B_keyword,          "def",     KEY,    "def")
TEST_INVALID(B_invalid_for,      "for")
TEST_1TOKEN (B_symbol_equal,     "==",      SYM,    "==")

TEST_2TOKENS(B_multi_tokens1,    "def  ab", KEY,    "def", ID, "ab")

Token multi_tokens2[] = { { .type = KEY, .text = "def", .line = 1 },
                          { .type = ID,  .text = "foo", .line = 1 },
                          { .type = SYM, .text = ";",   .line = 1 } };
TEST_TOKENS (B_multi_tokens2, "def foo;", 3, multi_tokens2)

TEST_0TOKENS(A_comments,         "// test")
TEST_1TOKEN (A_keyword_id,       "int3",    ID,     "int3")
TEST_2TOKENS(A_multi_dec_dec,    "0123",    DECLIT, "0", DECLIT, "123")

//My tests

//Reserved
TEST_INVALID(AW_invalid_callout,      "callout")
TEST_INVALID(AW_invalid_extends,      "extends")
TEST_INVALID(AW_invalid_new,      "new")
TEST_INVALID(AW_invalid_float,      "float")
TEST_INVALID(AW_invalid_null,      "null")

//Identifiers
TEST_INVALID(AW_invalid_start_underscore, "_foo")
TEST_INVALID(AW_invalid_start_underscore2,"_Bar123")
TEST_INVALID(AW_invalid_start_symbol1, "@var")
TEST_INVALID(AW_invalid_start_symbol2, "$foo")

//Symbols
TEST_1TOKEN(AW_symbol_lparen,     "(",      SYM,    "(")
TEST_1TOKEN(AW_symbol_rparen,     ")",      SYM,    ")")
TEST_1TOKEN(AW_symbol_lbrace,     "{",      SYM,    "{")
TEST_1TOKEN(AW_symbol_rbrace,     "}",      SYM,    "}")
TEST_1TOKEN(AW_symbol_lbracket,   "[",      SYM,    "[")
TEST_1TOKEN(AW_symbol_rbracket,   "]",      SYM,    "]")
TEST_1TOKEN(AW_symbol_comma,      ",",      SYM,    ",")
TEST_1TOKEN(AW_symbol_semicolon,  ";",      SYM,    ";")
TEST_1TOKEN(AW_symbol_assign,     "=",      SYM,    "=")
TEST_1TOKEN(AW_symbol_plus,       "+",      SYM,    "+")
TEST_1TOKEN(AW_symbol_minus,      "-",      SYM,    "-")
TEST_1TOKEN(AW_symbol_mult,       "*",      SYM,    "*")
TEST_1TOKEN(AW_symbol_div,        "/",      SYM,    "/")
TEST_1TOKEN(AW_symbol_mod,        "%",      SYM,    "%")
TEST_1TOKEN(AW_symbol_lt,         "<",      SYM,    "<")
TEST_1TOKEN(AW_symbol_gt,         ">",      SYM,    ">")
TEST_1TOKEN(AW_symbol_le,         "<=",     SYM,    "<=")
TEST_1TOKEN(AW_symbol_ge,         ">=",     SYM,    ">=")
TEST_1TOKEN(AW_symbol_eq,         "==",     SYM,    "==")
TEST_1TOKEN(AW_symbol_neq,        "!=",     SYM,    "!=")
TEST_1TOKEN(AW_symbol_and,        "&&",     SYM,    "&&")
TEST_1TOKEN(AW_symbol_or,         "||",     SYM,    "||")
TEST_1TOKEN(AW_symbol_not,        "!",      SYM,    "!")


#endif

/**
 * @brief Register all test cases
 * @param s Test suite to which the tests should be added
 */
void public_tests (Suite *s)
{
    TCase *tc = tcase_create ("Public");
    TEST(D_symbol);
    TEST(D_single_digit);
    TEST(D_single_letter_id);
    TEST(D_multi_letter_id);
    TEST(D_invalid_symbol);
    TEST(D_invalid_id);
    TEST(D_multi_tokens);
    TEST(C_string);
    TEST(C_symbol);
    TEST(C_invalid_symbol);
    TEST(C_hex);
    TEST(C_multi_tokens);
    TEST(B_keyword);
    TEST(B_invalid_for);
    TEST(B_symbol_equal);
    TEST(B_multi_tokens1);
    TEST(B_multi_tokens2);
    TEST(A_comments);
    TEST(A_keyword_id);
    TEST(A_multi_dec_dec);

    //My tests

    //Reserved words
    TEST(AW_invalid_callout);
    TEST(AW_invalid_extends);
    TEST(AW_invalid_new);
    TEST(AW_invalid_float);
    TEST(AW_invalid_null);

    //Identifiers
    TEST(AW_invalid_start_underscore);
    TEST(AW_invalid_start_underscore2);
    TEST(AW_invalid_start_symbol1);
    TEST(AW_invalid_start_symbol2);

    //Symbols
    TEST(AW_symbol_lparen);      
    TEST(AW_symbol_rparen);     
    TEST(AW_symbol_lbrace);      
    TEST(AW_symbol_rbrace);      
    TEST(AW_symbol_lbracket);    
    TEST(AW_symbol_rbracket);    
    TEST(AW_symbol_comma);       
    TEST(AW_symbol_semicolon);   
    TEST(AW_symbol_assign);      
    TEST(AW_symbol_plus);        
    TEST(AW_symbol_minus);       
    TEST(AW_symbol_mult);        
    TEST(AW_symbol_div);         
    TEST(AW_symbol_mod);         
    TEST(AW_symbol_lt);          
    TEST(AW_symbol_gt);         
    TEST(AW_symbol_not);
    TEST(AW_symbol_le);          
    TEST(AW_symbol_ge);          
    TEST(AW_symbol_eq);          
    TEST(AW_symbol_neq);         
    TEST(AW_symbol_and);         
    TEST(AW_symbol_or);

    suite_add_tcase (s, tc);
}

