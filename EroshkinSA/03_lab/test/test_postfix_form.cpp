#include "postfix_form.h"
#include <gtest/gtest.h>

TEST(ArithmeticExpression, can_create_correct_ar_exp) {
	EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c"));
}

TEST(ArithmeticExpression, unfinished_parentheses_sequence) {
	EXPECT_ANY_THROW(ArithmeticExpression("(a+b))"));
}

TEST(ArithmeticExpression, incorrect_parentheses_sequence) {
	EXPECT_ANY_THROW(ArithmeticExpression("(a+(b)"));
}

TEST(ArithmeticExpression, missing_operator_between_brackets) {
	EXPECT_ANY_THROW(ArithmeticExpression("(a+b)(c-d)"));
}

TEST(ArithmeticExpression, cant_start_with_not_unary_minus_operation) {
	EXPECT_ANY_THROW(ArithmeticExpression("*a+(b+c)"));
}

TEST(ArithmeticExpression, can_start_with_unary_minus) {
	EXPECT_NO_THROW(ArithmeticExpression("-a+(b+c)"));
}

TEST(ArithmeticExpression, operand_right_before_bracket_case) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(b+c)"));
}

TEST(ArithmeticExpression, operand_right_after_bracket_case) {
	EXPECT_ANY_THROW(ArithmeticExpression("(b+c)a"));
}

TEST(ArithmeticExpression, two_operations_in_a_row) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(b+-c)"));
}

TEST(ArithmeticExpression, two_operands_in_a_row) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(bc-d)"));
}

TEST(ArithmeticExpression, operation_right_after_bracket) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(*b+c)"));
}

TEST(ArithmeticExpression, can_use_unary_minus_after_bracket) {
	EXPECT_NO_THROW(ArithmeticExpression("a*(-b+c)"));
}

TEST(ArithmeticExpression, operation_right_before_bracket) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(*b+c/)"));
}

TEST(ArithmeticExpression, cant_use_minus_before_bracket) {
	EXPECT_ANY_THROW(ArithmeticExpression("a(b+c-)"));
}

TEST(ArithmeticExpression, cant_end_with_any_operation) {
	EXPECT_ANY_THROW(ArithmeticExpression("-a+(b+c)+"));
}


TEST(ArithmeticExpression, can_get_postfix_form) {
	ArithmeticExpression ae("a + b");               
	EXPECT_NO_THROW(ae.getPostfixForm());
}
TEST(ArithmeticExpression, correct_postfix_form_on_simple_expression) {
	ArithmeticExpression ae("a - b");             // Better: string == string OR smth with vector<Token*>?
	EXPECT_EQ(ae.getPostfixForm(), "a b - ");
}
TEST(ArithmeticExpression, correct_postfix_form_on_expression_with_brackets) {
	ArithmeticExpression ae("(a - b) + (c / d)");
	EXPECT_EQ(ae.getPostfixForm(), "a b - c d / + ");
}

TEST(ArithmeticExpression, correct_postfix_form_on_expression_with_unary_minus_in_the_beggining) {
	ArithmeticExpression ae("-a - b");
	EXPECT_EQ(ae.getPostfixForm(), "a - b - ");
}

TEST(ArithmeticExpression, correct_postfix_form_on_expression_with_unary_minus_in_the_middle) {
	ArithmeticExpression ae("a + b / (-c * d)");
	EXPECT_EQ(ae.getPostfixForm(), "a b 0 c d * - / + ");
}

TEST(ArithmeticExpression, correct_postfix_form_multiplication_early_then_addition) {
	ArithmeticExpression ae("a + b * c");
	EXPECT_EQ(ae.getPostfixForm(), "a b c * + ");
}

TEST(ArithmeticExpression, correct_postfix_form_of_complicated_expression) {
	ArithmeticExpression ae("(a1 * b_5 + 0.5) - (a / (12.25 - AA)) - ((a + b) * c)");
	EXPECT_EQ(ae.getPostfixForm(), "a1 b_5 * 0.5 + a 12.25 AA - / - a b + c * - ");
}

TEST(ArithmeticExpression, can_get_unique_operands) {
	ArithmeticExpression ae("(a * b + c) - (a / (f - g)) - ((a + b) * c)");
	EXPECT_NO_THROW(ae.getUniqueOperands());
}

TEST(ArithmeticExpression, operands_truly_unique) {
	ArithmeticExpression ae("(AA * b_15 + c) - (a / (f - g)) - ((a + b) * c)");
	vector<string> op = { "AA", "b_15", "c", "a", "f", "g", "b" }, ans;
	ae.getUniqueOperandsAsStrings(ans);
	EXPECT_EQ(ans, op);
}

TEST(ArithmeticExpression, can_compute_on_correct_data) {
	ArithmeticExpression ae("a1 + b_2 / C");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 12.0); v.push_back(&a);
	TokenVariable b("b_2", 5.0); v.push_back(&b);
	TokenVariable c("C", 2.0); v.push_back(&c);
	EXPECT_NO_THROW(ae.compute(v));
}

TEST(ArithmeticExpression, cant_compute_on_incorrect_data) {
	ArithmeticExpression ae("a1 + b_2 / C");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 12.0); v.push_back(&a);
	TokenVariable b("b_2", 5.0); v.push_back(&b);
	TokenVariable c("C", 0.0); v.push_back(&c);
	EXPECT_ANY_THROW(ae.compute(v));
}

TEST(ArithmeticExpression, compute_is_correct_simple) {
	ArithmeticExpression ae("a1 + b_2 / C");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 12.0); v.push_back(&a);
	TokenVariable b("b_2", 5.0); v.push_back(&b);
	TokenVariable c("C", 2.0); v.push_back(&c);
	EXPECT_EQ(ae.compute(v), 14.5);
}

TEST(ArithmeticExpression, compute_is_correct_with_unary_minus_in_the_middle) {
	ArithmeticExpression ae("a1 + b_2 / (-C)");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 12.0); v.push_back(&a);
	TokenVariable b("b_2", 5.0); v.push_back(&b);
	TokenVariable c("C", 2.0); v.push_back(&c);
	EXPECT_EQ(ae.compute(v), 9.5);
}

TEST(ArithmeticExpression, compute_is_correct_with_unary_minus_in_the_begginig) {
	ArithmeticExpression ae("-a1 + b_2 / C");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 12.0); v.push_back(&a);
	TokenVariable b("b_2", 5.0); v.push_back(&b);
	TokenVariable c("C", 2.0); v.push_back(&c);
	EXPECT_EQ(ae.compute(v), -9.5);
}

TEST(ArithmeticExpression, compute_is_correct_complicated) {
	ArithmeticExpression ae("(a1 * b_2 + C) - (a1 / (FFF - g)) - ((a1 + b_2) * C) + 12.25");
	vector<TokenVariable*> v;
	TokenVariable a("a1", 1.0); v.push_back(&a);
	TokenVariable b("b_2", 2.0); v.push_back(&b);
	TokenVariable c("C", 3.0); v.push_back(&c);
	TokenVariable g("g", 4.0); v.push_back(&g);
	TokenVariable f("FFF", 5.0); v.push_back(&f);
	EXPECT_EQ(ae.compute(v), 7.25);
}