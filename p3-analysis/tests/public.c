/**
 * @file public.c
 * @brief Public test cases (and location for new tests)
 * 
 * This file provides a few basic sanity test cases and a location to add new tests.
 */

#include "testsuite.h"

#ifndef SKIP_IN_DOXYGEN

/*
 * Test a variety of valid programs to make sure the analysis doesn't report
 * an error
 */

TEST_VALID_MAIN(D_trivial, "return 0;")
TEST_VALID_MAIN(C_assign,  "int i; i = 3; return 0;")

/*
 * Test a variety of invalid programs to make sure the analysis reports an
 * error.
 */

TEST_INVALID(D_invalid_no_main,        "int a;")
TEST_INVALID_MAIN(D_invalid_void_var,  "void a;")
TEST_INVALID_MAIN(D_invalid_undef_var, "return a;")
TEST_INVALID_MAIN(C_invalid_break,    "break; return 0;")
TEST_INVALID(C_var_type_mismatch,     "int x; def int main() { x=false; return 0; }")
TEST_INVALID(C_invalid_conditional,   "def int main() { if (1) { return 0; } }")
TEST_INVALID_MAIN(B_invalid_dup_var_global, "int a; bool b; int a; return 0;")
TEST_INVALID(B_expr_type_mismatch,    "def int main() { int i; i = true+4; return 0; }")
TEST_INVALID(B_mismatched_parameters, "def int main() { foo(true, true); return 0; } "
                                      "def void foo(int i, bool b) { return; } ")
TEST_INVALID(A_invalid_main_var,      "int main; def int foo(int a) { return 0; }")

//invalid return types
TEST_INVALID(AW_invalid_return_one, "def int main() { return true; }")
TEST_INVALID(AW_invalid_return_two, "def int main() { return false; }")
TEST_INVALID(AW_invalid_return_three, "def int main() { bool b; b=true; return b; }")
TEST_INVALID(AW_invalid_return_four, "def int main() { int i; i=3; return i<4; }")
TEST_INVALID(AW_invalid_return_five, "def int main() { int i; i=3; return i==4; }")
TEST_INVALID(AW_invalid_return_six, "def int main() { int i; i=3; return i!=4; }")
TEST_INVALID(AW_invalid_return_seven, "def int main() { int i; i=3; return i<=4; }")
TEST_INVALID(AW_invalid_return_eight, "def int main() { int j; int i; i=3; j=3 return (i && j)<4; }")
TEST_INVALID(AW_invalid_missing_return, "def int f() { int x; } def int main() { return 0; }")

//invalid breaks and continues
TEST_INVALID(AW_invalid_break_one, "def void main() { break; }")
TEST_INVALID(AW_invalid_break_two, "def void main() { if (true) { break; } }")
TEST_INVALID(AW_invalid_break_three, "def void main() { { break; } }")
TEST_INVALID(AW_invalid_continue_one, "def void main() { continue; }")
TEST_INVALID(AW_invalid_continue_two, "def void main() { if (false) { continue; } }")
TEST_INVALID(AW_invalid_continue_three, "def void main() { { continue; } }")
TEST_INVALID(AW_invalid_break_continue_mix, "def void main() { break; continue; }")
TEST_INVALID(AW_invalid_break_after_loop, "def void main() { while (true) { } break; }")
TEST_INVALID(AW_invalid_continue_after_loop, "def void main() { while (false) { } continue; }")
TEST_INVALID(AW_invalid_nested_break_outside, "def void main() { while (true) { if (true) { } } break; }")

//arrays 
TEST_INVALID(AW_invalid_array_zero_one, "int a[0]; def int main() {  return 0; }")
TEST_INVALID(AW_invalid_array_zero_two, "bool b[0]; def int main() { return 0; }")
TEST_INVALID(AW_invalid_local_array_one, "def int main() { int a[5]; return 0; }")
TEST_INVALID(AW_invalid_local_array_two, "def int main() { bool b[2]; return 0; }")
TEST_INVALID(AW_invalid_global_void_array, "void a[5]; def int main() { return 0; }")

//void variables
TEST_INVALID(AW_invalid_void_var_one, "def int main() { void x; return 0; }")
TEST_INVALID(AW_invalid_void_var_two, "def int main() { void arr[5]; return 0; }")
TEST_INVALID(AW_invalid_void_var_three, "def int main() { void x; x = 3; return 0; }")

//undefined variables
TEST_INVALID(AW_invalid_undefined_one, "def int main() { x = 5; return 0; }")
TEST_INVALID(AW_invalid_undefined_two, "def int main() { int a; a = b; return 0; }")
TEST_INVALID(AW_invalid_undefined_three, "def int main() { return a; }")

//missing or incorrect main
TEST_INVALID(AW_invalid_main_missing,      "def int f() { return 0; }")
TEST_INVALID(AW_invalid_main_wrong_return, "def bool main() { return true; }")
TEST_INVALID(AW_invalid_main_with_params,  "def int main(int x) { return x; }")
TEST_INVALID(AW_invalid_main_redeclared,   "def int main() { return 0; } def int main() { return 1; }")

//duplicates
TEST_INVALID(AW_invalid_func_redeclare, "def int f() { return 1; } def int f() { return 2; } def int main() { return 0; }")


//valid programs, C level
TEST_VALID(AW_valid_main_basic, "def int main() { return 0; }")
TEST_VALID(AW_valid_loop_break, "def int main() { while (true) { break; } return 0; }")
TEST_VALID(AW_valid_loop_continue, "def int main() { while (false) { continue; } return 0; }")
TEST_VALID(AW_valid_bool_func, "def bool f() { return true; } def int main() { f(); return 0; }")


//B level
TEST_INVALID(AW_invalid_array_no_index, "def int main() { int a[5]; int x; x = a; return 0; }")
TEST_INVALID(AW_invalid_dup_var, "def int main() { int x; int x; return 0; }")
TEST_INVALID(AW_invalid_index_type, "int a[5]; def int main() {  bool b; b = a[true]; return 0; }")
TEST_INVALID(AW_invalid_nested_type, "def int main() { int x; x = (3 < 4) + 5; return 0; }")
TEST_VALID(AW_valid_array_access, "int a[5]; def int main() {  int x; x = a[0]; return 0; }")

// type inference and operator checks
TEST_INVALID(AW_invalid_type_add, "def int main() { bool b; int x; x = b + 3; return 0; }")
TEST_INVALID(AW_invalid_type_and, "def int main() { int a; int b; if (a && b) { return 0; } return 0; }")
TEST_INVALID(AW_invalid_type_not, "def int main() { int i; i = !3; return 0; }")
TEST_INVALID(AW_invalid_type_comp, "def int main() { bool b; int x; x = (b < 5); return 0; }")

// duplicate variable declarations (same scope)
TEST_INVALID(AW_invalid_dup_global, "int a; int a; def int main() { return 0; }")
TEST_INVALID(AW_invalid_dup_local,  "def int main() { int x; int x; return 0; }")
TEST_INVALID(AW_invalid_dup_nested, "def int main() { int x; { int x; int x; } return 0; }")

// duplicate function declarations
TEST_INVALID(AW_invalid_dup_func, "def int f() { return 1; } def int f() { return 2; } def int main() { return 0; }")

// array access without index
TEST_INVALID(AW_invalid_array_no_index_one, "def int main() { int a[3]; a = 2; return 0; }")
TEST_INVALID(AW_invalid_array_no_index_two, "int arr[4]; def int main() { int x; x = arr; return x; }")
TEST_INVALID(AW_invalid_array_access_void, "def int main() { int a[2]; a = a[0]; return 0; }")

// array index wrong type
TEST_INVALID(AW_invalid_array_index_bool, "def int main() { int a[5]; bool b; a[b] = 3; return 0; }")
TEST_INVALID(AW_invalid_array_index_func, "def int f() { return 1; } def int main() { int a[4]; a[f] = 2; return 0; }")

// nested scopes with valid shadowing
TEST_INVALID(AW_invalid_shadow, "int x; def int main() { int x; x = 3; { int x; x = 4; } return x; }")

// simple arithmetic and conditionals
TEST_VALID(AW_valid_basic_ops, "def int main() { int x; int y; x = 3 + 2 * 4; if (x < 10) { x = x - 1; } return x; }")

// boolean expressions
TEST_VALID(AW_valid_bool_ops, "def int main() { bool a; bool b; a = true; b = false; if (a || b) { return 0; } return 1; }")


// array accesses with valid indices
TEST_VALID(AW_valid_array_access_B, "int nums[3]; def int main() { nums[0] = 5; nums[1] = nums[0] + 2; return nums[1]; }")

// valid unary operations
TEST_VALID(AW_valid_unary, "def int main() { bool b; b = !false; return 0; }")

// valid function calls and types
TEST_VALID(AW_valid_func_chain, "def int f(int x) { return x + 1; } def int main() { int y; y = f(3); return y; }")

#endif

/**
 * @brief Register all test cases
 * 
 * @param s Test suite to which the tests should be added
 */
void public_tests (Suite *s)
{
    TCase *tc = tcase_create ("Public");

    TEST(D_trivial);
    TEST(D_invalid_no_main);
    TEST(D_invalid_void_var);
    TEST(D_invalid_undef_var);

    TEST(C_assign);
    TEST(C_invalid_break);
    TEST(C_var_type_mismatch);
    TEST(C_invalid_conditional);

    TEST(B_invalid_dup_var_global);
    TEST(B_expr_type_mismatch);
    TEST(B_mismatched_parameters);

    TEST(A_invalid_main_var);

    TEST(AW_invalid_return_one);
    TEST(AW_invalid_return_two);
    TEST(AW_invalid_return_three);
    TEST(AW_invalid_return_four);
    TEST(AW_invalid_return_five);
    TEST(AW_invalid_return_six);
    TEST(AW_invalid_return_seven);
    TEST(AW_invalid_return_eight);

    TEST(AW_invalid_break_one);
    TEST(AW_invalid_break_two);
    TEST(AW_invalid_break_three);
    TEST(AW_invalid_continue_one);
    TEST(AW_invalid_continue_two);
    TEST(AW_invalid_continue_three);
    TEST(AW_invalid_break_continue_mix);
    TEST(AW_invalid_break_after_loop);
    TEST(AW_invalid_continue_after_loop);
    TEST(AW_invalid_nested_break_outside);

    TEST(AW_invalid_array_zero_one);
    TEST(AW_invalid_array_zero_two);
    TEST(AW_invalid_void_var_one);
    TEST(AW_invalid_void_var_two);
    TEST(AW_invalid_void_var_three);
    TEST(AW_invalid_undefined_one);
    TEST(AW_invalid_undefined_two);
    TEST(AW_invalid_undefined_three);
    TEST(AW_invalid_main_missing);
    TEST(AW_invalid_main_wrong_return);
    TEST(AW_invalid_main_with_params);
    TEST(AW_invalid_main_redeclared);
    TEST(AW_valid_main_basic);
    TEST(AW_valid_loop_break);
    TEST(AW_valid_loop_continue);
    TEST(AW_valid_bool_func);
    TEST(AW_invalid_local_array_one);
    TEST(AW_invalid_local_array_two);
    TEST(AW_invalid_global_void_array);
    TEST(AW_invalid_missing_return);
    TEST(AW_invalid_func_redeclare);

    TEST(AW_invalid_dup_var);
    TEST(AW_invalid_array_no_index);
    TEST(AW_invalid_index_type);
    TEST(AW_invalid_nested_type);
    TEST(AW_valid_array_access);
    TEST(AW_invalid_type_add);
    TEST(AW_invalid_type_and);
    TEST(AW_invalid_type_not);
    TEST(AW_invalid_type_comp);
    TEST(AW_invalid_dup_global);
    TEST(AW_invalid_dup_local);
    TEST(AW_invalid_dup_nested);
    TEST(AW_invalid_dup_func);
    TEST(AW_invalid_array_no_index_one);
    TEST(AW_invalid_array_no_index_two);
    TEST(AW_invalid_array_access_void);
    TEST(AW_invalid_array_index_bool);
    TEST(AW_invalid_array_index_func);
    TEST(AW_valid_basic_ops);
    TEST(AW_valid_bool_ops);
    TEST(AW_invalid_shadow);
    TEST(AW_valid_unary);
    TEST(AW_valid_func_chain);
    TEST(AW_valid_array_access_B);
    
    suite_add_tcase (s, tc);
}

