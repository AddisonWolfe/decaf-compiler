/**
 * @file public.c
 * @brief Public test cases (and location for new tests)
 * 
 * This file provides a few basic sanity test cases and a location to add new tests.
 */

#include "testsuite.h"

#ifndef SKIP_IN_DOXYGEN

TEST_EXPRESSION(D_expr_add,    5, "2+3")
TEST_EXPRESSION(D_expr_mul,    6, "2*3")

TEST_EXPRESSION_WITH_REGS(D_expr_5regs,   5,  9, "2+3+4")
TEST_EXPRESSION_WITH_REGS(D_expr_13regs, 13, 35, "2+3+4+5+6+7+8")

TEST_EXPRESSION(C_expr_2regs, 10, "1+2+3+4")
TEST_EXPRESSION(C_expr_3regs, 10, "(1+2)+(3+4)")

TEST_PROGRAM(C_assign, 14, 
        "def int main() { "
        "  int a; a = 2 + 3 * 4; "
        "  return a; }")

TEST_PROGRAM(C_assign_multiple, 40, 
        "def int main() { "
        "  int a;"
        "  a = 2 + 3 * 4; " // 14
        "  a = a - 4 / 2; " // 12
        "  a = a * 3 + 4; " // 40
        "  return a; }")

TEST_PROGRAM(C_conditional, 3, 
        "def int main() { "
        "  if (true) { return 2+1; } "
        "  else { return 3+1; } }")

TEST_PROGRAM(C_while, 10, 
        "def int main() { "
        "  int a; a = 0; "
        "  while (a < 10) { a = a + 1; } "
        "  return a; }")

TEST_PROGRAM(B_func_call, 5, 
        "def int add(int a, int b) { return a + b; } "
        "def int main() { return add(2,3); }")

TEST_PROGRAM(B_spilled_regs, 72, 
        "def int main() { "
        "  return (((1+2)+(3+4))+((5+6)+(7+8)))+"
        "         (((1+2)+(3+4))+((5+6)+(7+8))); }")

TEST_PROGRAM(AW_C_level_straight_spill, 36,
    "def int main() { "
    "  return 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8; "
    "}")

TEST_PROGRAM(AW_C_level_var_plus_expression, 41,
    "def int main() { "
    "  int a; a = 5; "
    "  return a + (1+2+3+4+5+6+7+8); "
    "}")

TEST_PROGRAM(AW_C_level_var_spill_reload, 25,
    "def int main() { "
    "  int a; int b; "
    "  a = 10; "
    "  b = a + 5; "
    "  return b + a; "
    "}")


TEST_PROGRAM(AW_C_level_conditional_spill, 31,
    "def int main() { "
    "  int a; a = 10; "
    "  if (1 < 2) { "
    "    return a + (1+2+3+4+5+6); "
    "  } else { "
    "    return a - (6+5+4+3+2+1); "
    "  } "
    "}")


TEST_PROGRAM(AW_C_level_loop_spill, 15,
    "def int main() { "
    "  int a; a = 0; "
    "  while (a < 3) { "
    "    a = a + (1+2+3+4+5); "
    "  } "
    "  return a; "
    "}")


TEST_PROGRAM(AW_C_level_loop_condition_spill, 15,
    "def int main() { "
    "  int a; a = 0; "
    "  while (a < (1+2+3+4+5)) { "
    "    a = a + 1; "
    "  } "
    "  return a; "
    "}")


TEST_PROGRAM(AW_C_level_multi_var_spill, 45,
    "def int main() { "
    "  int a; int b; int c; "
    "  a = 1; b = 2; c = 3; "
    "  return a + b + c + (4+5+6+7+8+9); "
    "}")


TEST_PROGRAM(AW_C_level_nested_control_flow, 10,
    "def int main() { "
    "  int a; a = 0; "
    "  while (a < 5) { "
    "    if (a % 2 == 0) { "
    "      a = a + (1+2+3+4); "
    "    } else { "
    "      a = a + 1; "
    "    } "
    "  } "
    "  return a; "
    "}")


TEST_PROGRAM(AW_C_level_unary_spill, 16,
    "def int main() { "
    "  int a; a = 5; "
    "  return -a + (1+2+3+4+5+6); "
    "}")


TEST_PROGRAM(AW_C_level_boolean_spill, 10,
    "def int main() { "
    "  bool x; x = true; "
    "  if (x && (1 < 2)) { "
    "    return 10; "
    "  } else { "
    "    return 20; "
    "  } "
    "}")

TEST_PROGRAM(AW_B_level_simple_call, 5,
    "def int add(int x, int y) { return x + y; } "
    "def int main() { return add(2, 3); }")


TEST_PROGRAM(AW_B_level_call_with_expression_args, 15,
    "def int add(int a, int b) { return a + b; } "
    "def int main() { return add(1+2+3, 4+5); }")


TEST_PROGRAM(AW_B_level_live_across_call, 15,
    "def int f() { return 10; } "
    "def int main() { "
    "  int a; a = 5; "
    "  f(); "
    "  return a + 10; "
    "}")


TEST_PROGRAM(AW_B_level_multi_live_across_call, 100,
    "def int f() { return 1; } "
    "def int main() { "
    "  int a; int b; "
    "  a = 30; b = 70; "
    "  f(); "
    "  return a + b; "
    "}")


TEST_PROGRAM(AW_B_level_deep_arg_expression, 36,
    "def int id(int x) { return x; } "
    "def int main() { "
    "  return id(1+2+3+4+5+6+7+8); "
    "}")


TEST_PROGRAM(AW_B_level_two_deep_args, 55,
    "def int add(int a, int b) { return a + b; } "
    "def int main() { "
    "  return add(1+2+3+4+5+6, 7+8+9+10); "
    "}")


TEST_PROGRAM(AW_B_level_call_in_expression, 9,
    "def int f(int x) { return x + 1; } "
    "def int main() { "
    "  return f(3) + f(4); "
    "}")


TEST_PROGRAM(AW_B_level_expr_call_mix, 30,
    "def int f(int y) { return y * 2; } "
    "def int main() { "
    "  int a; a = 10; "
    "  return a + f(a); "
    "}")


TEST_PROGRAM(AW_B_level_recursion_simple, 120,
    "def int fact(int n) { "
    "  if (n == 1) {return 1;} "
    "  return n * fact(n-1); "
    "} "
    "def int main() { return fact(5); }")


TEST_PROGRAM(AW_B_level_mutual_recursion, 4,
    "def int f(int x) { "
    "  if (x == 0) {return 0;} "
    "  return g(x - 1) + 1; "
    "} "
    "def int g(int x) { "
    "  if (x == 0) {return 0;} "
    "  return f(x - 1) + 1; "
    "} "
    "def int main() { return f(4); }")


/* =======================
 * A-LEVEL TESTS (AW_A_level_...)
 * ======================= */

/* 1. Complex boolean logic with arithmetic and comparisons */
TEST_PROGRAM(AW_A_level_bool_complex, 1,
    "def int main() { "
    "  int a; int b; int c; "
    "  a = 3; b = 5; c = 7; "
    "  if ((a < b && b < c && a + b < c + c && c != 0) || (a > 10)) { "
    "    return 1; "
    "  } else { "
    "    return 0; "
    "  } "
    "}"
)

/* 2. while + break + continue with heavy expression register pressure */
TEST_PROGRAM(AW_A_level_loop_break_continue, 61,
    "def int main() { "
    "  int a; int acc; "
    "  a = 0; acc = 0; "
    "  while (a < 10) { "
    "    a = a + 1; "
    "    if (a == 3) { "
    "      continue; "
    "    } "
    "    if (a == 8) { "
    "      break; "
    "    } "
    "    acc = acc + (a + 1 + 2 + 3); "
    "  } "
    "  return acc; "
    "}"
)

/* 3. Multiple function calls inside a single expression */
TEST_PROGRAM(AW_A_level_calls_in_expression, 16,
    "def int f(int x) { return x + 1; } "
    "def int g(int x) { return x * 2; } "
    "def int h(int x, int y) { return x - y; } "
    "def int main() { "
    "  int a; int b; "
    "  a = 3; "
    "  b = 4; "
    "  return f(a) + g(b) + h(f(5), g(1)); "
    "}"
)

/* 4. Recursive sum (different recursion shape than factorial) */
TEST_PROGRAM(AW_A_level_recursion_sumTo, 55,
    "def int sumTo(int n) { "
    "  if (n == 0) { "
    "    return 0; "
    "  } "
    "  return n + sumTo(n - 1); "
    "} "
    "def int main() { "
    "  return sumTo(10); "
    "}"
)

/* 5. Multi-argument function with large pre-call expressions and reuse */
TEST_PROGRAM(AW_A_level_multi_arg_heavy, 186,
    "def int add3(int a, int b, int c) { "
    "  return a + b + c; "
    "} "
    "def int main() { "
    "  int x; int y; int z; "
    "  x = 1 + 2 + 3 + 4; "      
    "  y = x + 5 + 6 + 7; "      
    "  z = y + 8 + 9 + 10; "     
    "  return add3(x, y, z) + x + y + z; " 
    "}"
)

/* 6. Complex condition in a loop with arithmetic updates */
TEST_PROGRAM(AW_A_level_bool_in_loop, 3,
    "def int main() { "
    "  int a; int b; int c; int count; "
    "  a = 1; b = 2; c = 3; count = 0; "
    "  while (a < 20) { "
    "    if ((a < b && b < c) || (a + b > c + 1)) { "
    "      count = count + 1; "
    "    } "
    "    a = a + (b + c); "
    "    b = b + 1; "
    "    c = c + 2; "
    "  } "
    "  return count; "
    "}"
)

/* 7. Nested loops with inner function call and early breaks */
TEST_PROGRAM(AW_A_level_nested_loops_calls, 22,
    "def int inc(int x) { return x + 1; } "
    "def int main() { "
    "  int i; int j; int acc; "
    "  i = 0; acc = 0; "
    "  while (i < 5) { "
    "    j = 0; "
    "    while (j < 3) { "
    "      acc = acc + inc(i + j); "
    "      if (acc > 20) { "
    "        break; "
    "      } "
    "      j = j + 1; "
    "    } "
    "    if (acc > 20) { "
    "      break; "
    "    } "
    "    i = i + 1; "
    "  } "
    "  return acc; "
    "}"
)

/* 8. Many temps live across multiple calls (CALL spill torture) */
TEST_PROGRAM(AW_A_level_call_spill_torture, 320,
    "def int id(int x) { return x; } "
    "def int main() { "
    "  int a; int b; int c; int d; int e; "
    "  a = 1 + 2 + 3 + 4; "          /* 10   */ 
    "  b = a + 5 + 6 + 7; "          /* 28   */ 
    "  c = b + 8 + 9 + 10; "         /* 55   */ 
    "  d = c + 11 + 12 + 13; "       /* 91   */ 
    "  e = d + 14 + 15 + 16; "       /* 136  */ 
    "  return id(a) + id(b) + id(c) + id(d) + id(e); " /* 320 */ 
    "}"
)

TEST_PROGRAM(AW_A_level_massive_temp_storm, 210,
    "def int main() { "
    "  return "
    "    (1+2+3+4+5+6+7+8+9+10) + "
    "    (11+12+13+14+15+16+17+18+19+20); "
    "}"
)

TEST_PROGRAM(AW_A_level_mutual_recursion, 7,
    "def int A(int x) { "
    "  if (x == 0) {return 1;} "
    "  return x + B(x-1); "
    "} "
    "def int B(int x) { "
    "  if (x == 0) {return 1;} "
    "  return x + A(x-1); "
    "} "
    "def int main() { return A(3); }"
)

TEST_PROGRAM(AW_A_level_arrays_calls, 23,
    "  int a[5]; "
    "def int f(int x) { return x + 1; } "
    "def int main() { "
    "  a[0] = 3; "
    "  a[1] = 7; "
    "  a[2] = 10; "
    "  return f(a[0]) + f(a[1]) + f(a[2]); "
    "}"
)
#endif

/**
 * @brief Register all test cases
 * 
 * @param s Test suite to which the tests should be added
 */
void public_tests (Suite *s)
{
    TCase *tc = tcase_create ("Public");

    TEST(D_expr_add);
    TEST(D_expr_mul);
    TEST(D_expr_5regs);
    TEST(D_expr_13regs);

    TEST(C_expr_2regs);
    TEST(C_expr_3regs);
    TEST(C_assign);
    TEST(C_assign_multiple);
    TEST(C_conditional);
    TEST(C_while);

    TEST(B_func_call);
    TEST(B_spilled_regs);
    TEST(AW_C_level_straight_spill);
    TEST(AW_C_level_var_plus_expression);
    TEST(AW_C_level_var_spill_reload);
    TEST(AW_C_level_conditional_spill);
    TEST(AW_C_level_loop_spill);
    TEST(AW_C_level_loop_condition_spill);
    TEST(AW_C_level_multi_var_spill);
    TEST(AW_C_level_nested_control_flow);
    TEST(AW_C_level_unary_spill);
    TEST(AW_C_level_boolean_spill);
    TEST(AW_B_level_simple_call);
    TEST(AW_B_level_call_with_expression_args);
    TEST(AW_B_level_live_across_call);
    TEST(AW_B_level_multi_live_across_call);
    TEST(AW_B_level_deep_arg_expression);
    TEST(AW_B_level_two_deep_args);
    TEST(AW_B_level_call_in_expression);
    TEST(AW_B_level_expr_call_mix);
    TEST(AW_B_level_recursion_simple);
    TEST(AW_B_level_mutual_recursion);
    TEST(AW_A_level_bool_complex);
    TEST(AW_A_level_loop_break_continue);
    TEST(AW_A_level_calls_in_expression);
    TEST(AW_A_level_recursion_sumTo);
    TEST(AW_A_level_multi_arg_heavy);
    TEST(AW_A_level_bool_in_loop);
    TEST(AW_A_level_nested_loops_calls);
    TEST(AW_A_level_call_spill_torture);
    TEST(AW_A_level_massive_temp_storm);
    TEST(AW_A_level_mutual_recursion);
    TEST(AW_A_level_arrays_calls);

    suite_add_tcase (s, tc);
}

