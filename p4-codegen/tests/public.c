/**
 * @file public.c
 * @brief Public test cases (and location for new tests)
 * 
 * This file provides a few basic sanity test cases and a location to add new tests.
 */

#include "testsuite.h"

#ifndef SKIP_IN_DOXYGEN

TEST_PROGRAM(D_sanity_zero, 0, "def int main() { return 0; }")

TEST_EXPRESSION(D_expr_int,   7, "7")
TEST_EXPRESSION(D_expr_add,   5, "2+3")
TEST_EXPRESSION(D_expr_long, 10, "1+2+3+4")

TEST_EXPRESSION(D_expr_sanity_zero, 0, "0")

TEST_EXPRESSION(C_expr_sub, -1, "2-3")
TEST_EXPRESSION(C_expr_mult, 6, "2*3")
TEST_EXPRESSION(C_expr_div, 2, "12/6")
TEST_EXPRESSION(C_expr_negate, -4, "-4")
TEST_MAIN(C_assignment, 14, "int a; a = 2 + 3 * 4; return a;")
TEST_PROGRAM(C_global_assignment, 14, "int a; def int main() { a = 2 + 3 * 4; return a; }")


TEST_BOOL_EXPRESSION(B_expr_not_t, 0, "!true")

TEST_MAIN(B_conditional, 2,
        "  int r; "
        "  if (true) { r = 2; } "
        "  else { r = 3; } "
        "  return r;")

TEST_MAIN(B_whileloop, 10,
        "  int a; a = 0; "
        "  while (a < 10) { a = a + 1; } "
        "  return a;")

TEST_PROGRAM(B_funccall, 20,
        "def int ten() { return 10; } "
        "def int main() { return ten() + ten(); }")

TEST_PROGRAM(A_funccall_params, 5,
        "def int add(int a, int b) { return a + b; } "
        "def int main() { return add(2,3); }")

// ========== C-level: arithmetic ops, precedence, booleans ==========
TEST_EXPRESSION(C_expr_neg_add, 4, "7 + -3")
TEST_EXPRESSION(C_expr_precedence, 14, "2 + 3 * 4")
TEST_EXPRESSION(C_expr_paren, 20, "(2 + 3) * 4")
TEST_EXPRESSION(C_expr_chain, 6, "20 - 7 - 7")
TEST_MAIN(C_local_assign, 14,"int a; a = 2 + 3 * 4; return a;")
TEST_PROGRAM(C_global_assign, 14,"int a; def int main() { a = 2 + 3 * 4; return a; }")
TEST_PROGRAM(C_shadow_local, 5,"int a; def int main() { int a; a = 5; return a; }")
TEST_PROGRAM(C_shadow_global, 9,"int a; def int main() { int a; a = 9; return a; }")
TEST_MAIN(C_locals_multi, 12,"int a; int b; a = 3; b = a * 5; return b - a;")
TEST_MAIN(C_expr_complex, 29,"int a; int b; int c; a = 3; b = 4; c = 5; return a*b + b*c - a*c + (a + b + c);")


// ========== B-level ==========
// Valid Decaf conditionals using booleans
TEST_MAIN(B_if_true_literal, 5,"int x; x = 0; if (true) { x = 5; } return x;")
TEST_MAIN(B_if_false_literal, 0,"int x; x = 0; if (false) { x = 5; } return x;")
TEST_MAIN(B_if_relational, 3,"int x; x = 0; if (4 < 5) { x = 3; } return x;")
TEST_MAIN(B_if_else_relational, 2,"int x; if (4 > 5) { x = 1; } else { x = 2; } return x;")
TEST_MAIN(B_nested_bool, 9,"int x; x = 2; if (x < 5) { if (true) { x = 9; } } return x;")
TEST_MAIN(B_if_basic, 5,"int a; a = 0; if (true) { a = 5; } return a;")
TEST_MAIN(B_if_false, 0,"int a; a = 0; if (false) { a = 5; } return a;")
TEST_MAIN(B_if_else_true,  1,"int a; a = 0; if (true) { a = 1; } else { a = 2; } return a;")
TEST_MAIN(B_if_else_false, 2,"int a; a = 0; if (false) { a = 1; } else { a = 2; } return a;")
TEST_MAIN(B_nested_if, 7,"int x; x = 2; if (x < 5) { if (x < 3) { x = 7; } } return x;")
TEST_MAIN(B_if_arith, 9,"int x; x = 4; if (x < 5) { x = x + 5; } return x;")
TEST_MAIN(B_while_simple, 5,"int x; x = 0; while (x < 5) { x = x + 1; } return x;")
TEST_MAIN(B_while_never_runs, 3,"int x; x = 3; while (false) { x = 9; } return x;")
TEST_MAIN(B_while_assign, 12,"int x; x = 3; while (x < 10) { x = x + 3; } return x;")
TEST_MAIN(B_while_relational, 4,"int x; x = 0; while (x <= 3) { x = x + 1; } return x;")
TEST_MAIN(B_while_nested, 6,"int x; int y; x = 0; y = 0;while (x < 2) {y = y + 3;x = x + 1;}return y;")
TEST_MAIN(B_while_if, 10,"int x; x = 0;while (x < 10) {if (x < 5) {x = x + 2;} else {x = x + 1;}}return x;")
TEST_MAIN(B_while_stop_mid, 3,"int x; x = 0;while (true) {x = x + 1;if (x == 3) { return x; }}return 0;")
TEST_MAIN(B_while_expr, 6,"int x; x = 0; while (x < 6) { x = (x + 2) - 1; } return x;")
TEST_MAIN(B_while_stateful, 8,"int x; x = 1;while (x < 5) {x = x * 2;}return x;")


TEST_PROGRAM(F_call_one, 9,"def int add4(int x) { return x + 4; } def int main() { return add4(5); }")
TEST_PROGRAM(F_call_two, 20,"def int add(int a, int b) { return a + b; } def int main() { return add(7,13); }")
TEST_PROGRAM(F_call_in_expr, 17,"def int dbl(int x) { return x * 2; } def int main() { return 7 + dbl(5); }")
TEST_PROGRAM(F_call_nested, 15,"def int inc(int x) { return x + 1; } def int add(int a, int b) { return a + b; }def int main() {return add(inc(4), inc(9));}")
TEST_PROGRAM(F_call_conditional, 11,"def int bump(int x) { return x + 1; }def int main() {int v; v = 10;if (v < 15) { v = bump(v); }return v;}")
TEST_PROGRAM(F_call_in_while, 8,"def int inc(int x) { return x + 1; }def int main() {int x; x = 5;while (x < 8) {x = inc(x);}return x;}")
TEST_PROGRAM(F_call_noparam, 42,"def int foo() { return 42; } def int main() { return foo(); }")
TEST_PROGRAM(F_call_chain, 20,"def int inc(int x) { return x + 1; }def int dbl(int x) { return x * 2; }def int main() {return dbl(inc(9));}")
TEST_PROGRAM(B_comb_if_call, 30,"def int big(int n) { return n * 10; }def int main() {int x; x = 3;if (x < 5) { x = big(x); }return x;}")
TEST_PROGRAM(B_comb_call_in_cond, 1,"def int zero() { return 0; }def int main() {int x; x = 1;if (zero() == 0) { return x; }return 999;}")
TEST_PROGRAM(B_comb_while_call, 6,"def int inc(int x) { return x + 1; }def int main() {int x; x = 0;while (x < 5) { x = inc(x) + 1;   }return x;             }")
TEST_PROGRAM(B_comb_nested, 2,"def int bump(int x) { return x + 1; }def int main() {int x; x = 0;while (x < 2) {if (x == 1) { x = x + 1; }else { x = x + 2; }}return x;}")


//========== A-level: arrays ==========
TEST_PROGRAM(A_arr_simple, 7,"int a[5];def int main() {a[2] = 7;return a[2];}")
TEST_PROGRAM(A_arr_expr_index, 9,"int a[10];def int main() {int i;i = 3 - 1;a[i] = 9;return a[2];}")
TEST_PROGRAM(A_arr_overwrite, 4,"int a[3];def int main() {a[1] = 10;a[1] = 4;return a[1];}")
TEST_PROGRAM(A_arr_in_expr, 15,"int a[4];def int main() {a[0] = 5;return a[0] * 3;}")
TEST_PROGRAM(A_func_scalar_params, 30,"def int mult(int x, int y) {return x * y;}def int main() {return mult(5, 6);}")
TEST_PROGRAM(A_func_in_expr, 15,"def int inc(int x) {return x + 1;}def int main() {return inc(6) + inc(7);}")
TEST_PROGRAM(A_arr_and_call, 12,"int a[5];def int inc(int x) { return x + 1; }def int main() {a[1] = 5;return inc(a[1]) + 6;   }")
TEST_PROGRAM(A_arr_modify_then_call,30,"int a[5];def int doub(int x) { return x * 2; }def int main() { a[2] = 10;a[2] = a[2] + 5;   return doub(a[2]);   }")
TEST_PROGRAM(A_arr_chain_call, 20,"int a[5];def int inc(int x) { return x + 1; }def int dbl(int x) { return x * 2; }def int main() {a[1] = 9;return dbl(inc(a[1]));   }")
TEST_PROGRAM(A_arr_complex, 100,"int a[5];def int add10(int x) { return x + 10; }def int main() {int x;a[2] = 40;x = add10(a[2]);   return x + a[2] + 10;  }")
TEST_PROGRAM(A_arr_index_expr_1, 42,"int a[10];def int main() { int i; i = 1 + 2;        a[1 + 2] = 42;    return a[i];   }")
TEST_PROGRAM(A_arr_index_expr_2, 99,"int a[20];def int main() {   int x;   x = 2;   a[(x * 3) - 1] = 99;   return a[5];}")


#endif

/**
 * @brief Register all test cases
 * 
 * @param s Test suite to which the tests should be added
 */
void public_tests (Suite *s)
{
    TCase *tc = tcase_create ("Public");

    TEST(D_sanity_zero);
    TEST(D_expr_int);
    TEST(D_expr_add);
    TEST(D_expr_long);
    TEST(D_expr_sanity_zero);

    TEST(C_expr_negate);
    TEST(C_assignment);
    TEST(C_global_assignment);

    TEST(B_expr_not_t);
    TEST(B_conditional);
    TEST(B_whileloop);
    TEST(B_funccall);

    TEST(A_funccall_params);

    // ======== C Level ========
    TEST(C_expr_sub);
    TEST(C_expr_mult);
    TEST(C_expr_div);
    TEST(C_expr_neg_add);
    TEST(C_expr_precedence);
    TEST(C_expr_paren);
    TEST(C_expr_chain);
    TEST(C_local_assign);
    TEST(C_global_assign);
    TEST(C_shadow_local);
    TEST(C_shadow_global);
    TEST(C_locals_multi);
    TEST(C_expr_complex);


    // ======== B Level ========

    TEST(B_if_true_literal);
    TEST(B_if_false_literal);
    TEST(B_if_relational);
    TEST(B_if_else_relational);
    TEST(B_nested_bool);
    TEST(B_if_basic);
    TEST(B_if_false);
    TEST(B_if_else_true);
    TEST(B_if_else_false);
    TEST(B_nested_if);
    TEST(B_if_arith);

    TEST(B_while_simple);
    TEST(B_while_never_runs);
    TEST(B_while_assign);
    TEST(B_while_relational);
    TEST(B_while_nested);
    TEST(B_while_if);
    TEST(B_while_stop_mid);
    TEST(B_while_expr);
    TEST(B_while_stateful);

    TEST(F_call_one);
    TEST(F_call_two);
    TEST(F_call_in_expr);
    TEST(F_call_nested);
    TEST(F_call_conditional);
    TEST(F_call_in_while);
    TEST(F_call_noparam);
    TEST(F_call_chain);

    TEST(B_comb_if_call);
    TEST(B_comb_call_in_cond);
    TEST(B_comb_while_call);
    TEST(B_comb_nested);
    

    // ======== A Level ========
    TEST(A_arr_simple);
    TEST(A_arr_expr_index);
    TEST(A_arr_overwrite);
    TEST(A_arr_in_expr);
    TEST(A_func_scalar_params);
    TEST(A_func_in_expr);
    TEST(A_arr_and_call);
    TEST(A_arr_modify_then_call);
    TEST(A_arr_chain_call);
    TEST(A_arr_complex);
    TEST(A_arr_index_expr_1);
    TEST(A_arr_index_expr_2);


    suite_add_tcase (s, tc);
}

