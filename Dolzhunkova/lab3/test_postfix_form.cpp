#include "postfix_form.h"
#include <gtest.h>

TEST(test_postfix_form, transform_add)
{
    std::string infix = "A+B";
    auto postfix = Postfix(infix, stack_type::array);
	EXPECT_EQ("A B +", postfix.Get());
}

TEST(test_postfix_form, transform_subtraction)
{
    std::string infix = "A-B";
    auto postfix = Postfix(infix, stack_type::list);
	EXPECT_EQ("A B -", postfix.Get());
}

TEST(test_postfix_form, transform_multiplication)
{
    std::string infix = "A*B";
    auto postfix = Postfix(infix, stack_type::array);
	EXPECT_EQ("A B *", postfix.Get());
}

TEST(test_postfix_form, transform_division)
{
    std::string infix = "A/B";
    auto postfix = Postfix(infix, stack_type::list);
	EXPECT_EQ("A B /", postfix.Get());
}

TEST(test_postfix_form, calculate_add)
{
    std::string infix = "1+1";
    auto postfix = Postfix(infix, stack_type::array);
	EXPECT_EQ(2, postfix.Calculate());
}

TEST(test_postfix_form, calculate_subtraction)
{
    std::string infix = "2-1";
    auto postfix = Postfix(infix, stack_type::list);
	EXPECT_EQ(1, postfix.Calculate());
}

TEST(test_postfix_form, calculate_multiplication)
{
    std::string infix = "2*3";
    auto postfix = Postfix(infix, stack_type::array);
	EXPECT_EQ(6, postfix.Calculate());
}

TEST(test_postfix_form, calculate_division)
{
    std::string infix = "5/2";
    auto postfix = Postfix(infix, stack_type::list);
	EXPECT_EQ(2.5, postfix.Calculate());
}

TEST(test_postfix_form, calculate_operands_add)
{
    std::string infix = "A+B";
    auto postfix = Postfix(infix, stack_type::array);

    std::unordered_map<std::string, double> operands = {
        {"A", 1},
        {"B", 2},
    };

	EXPECT_EQ(3, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_subtraction)
{
    std::string infix = "A-B";
    auto postfix = Postfix(infix, stack_type::list);

    std::unordered_map<std::string, double> operands = {
        {"A", 2},
        {"B", 1},
    };

	EXPECT_EQ(1, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_multiplication)
{
    std::string infix = "A*B";
    auto postfix = Postfix(infix, stack_type::array);

    std::unordered_map<std::string, double> operands = {
        {"A", 4},
        {"B", 2},
    };

	EXPECT_EQ(8, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_division)
{
    std::string infix = "A/B";
    auto postfix = Postfix(infix, stack_type::list);

    std::unordered_map<std::string, double> operands = {
        {"A", 6},
        {"B", 2},
    };

	EXPECT_EQ(3, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_add_subtraction)
{
    std::string infix = "A+B-C";
    auto postfix = Postfix(infix, stack_type::array);

    std::unordered_map<std::string, double> operands = {
        {"A", 1},
        {"B", 2},
        {"C", 3},
    };

	EXPECT_EQ(0, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_add_subtraction_multiplication)
{
    std::string infix = "(A+B)-C*D";
    auto postfix = Postfix(infix, stack_type::list);

    std::unordered_map<std::string, double> operands = {
        {"A", 2},
        {"B", 2},
        {"C", 2},
        {"D", 2},
    };

	EXPECT_EQ(0, postfix.Calculate(operands));
}

TEST(test_postfix_form, calculate_operands_add_subtraction_multiplication_division)
{
    std::string infix = "(A+B-C)*D/X";
    auto postfix = Postfix(infix, stack_type::array);

    std::unordered_map<std::string, double> operands = {
        {"A", 2},
        {"B", 2},
        {"C", 2},
        {"D", 4},
        {"X", 2},
    };

	EXPECT_EQ(4, postfix.Calculate(operands));
}

TEST(test_postfix_form, transofrm_order1)
{
    std::string infix    = "A*B-A/C";
    std::string expected = "A B * A C / -";

    auto postfix = Postfix(infix, stack_type::list);

	EXPECT_EQ(expected, postfix.Get());
}

TEST(test_postfix_form, transofrm_order2)
{
    std::string infix    = "A+B+C+D+E+F+G";
    std::string expected = "A B + C + D + E + F + G +";

    auto postfix = Postfix(infix, stack_type::array);

	EXPECT_EQ(expected, postfix.Get());
}

TEST(test_postfix_form, transofrm_order3)
{
    std::string infix    = "F-(A-((B+C))+D)";
    std::string expected = "F A B C + - D + -";

    auto postfix = Postfix(infix, stack_type::list);

	EXPECT_EQ(expected, postfix.Get());
}

TEST(test_postfix_form, transofrm_order4)
{
    std::string infix    = "(A+A-C)*B/(B*C)";
    std::string expected = "A A + C - B * B C * /";

    auto postfix = Postfix(infix, stack_type::array);

	EXPECT_EQ(expected, postfix.Get());
}

TEST(test_postfix_form, transform_sin)
{
    std::string infix = "sin(A+B)*sin(C)";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ("A B + # C # *", postfix.Get());
}

TEST(test_postfix_form, transform_complex1)
{
    std::string infix = "sin(sin(-A+B)*sin(-C))";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ("A ~ B + # C ~ # * #", postfix.Get());
}

TEST(test_postfix_form, transform_complex2)
{
    std::string infix = "sin(sin(1.57)*sin(-1.57))";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ("1.57 # 1.57 ~ # * #", postfix.Get());
}

TEST(test_postfix_form, calculate_sin)
{
    std::string infix = "sin(1.57079633)";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_DOUBLE_EQ(1, postfix.Calculate());
}

TEST(test_postfix_form, calculate_complex)
{
    std::string infix = "sin(sin(1.57)+sin(-1.57))";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ(0, postfix.Calculate());
}

TEST(test_postfix_form, wrong_expression1)
{
    std::string infix = "1+&2.2.";
    EXPECT_THROW({ 
        try {
            auto postfix = Postfix(infix, stack_type::array);
        } catch (const std::invalid_argument& e) {
            EXPECT_STREQ("unknown symbol at index 3", e.what());
            throw;
        } 
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression2)
{
    std::string infix = "1+.2.2.";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operand begins with dot at index 3", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression3)
{
    std::string infix = "1+2.2.2";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("two dots in operand at index 6", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression4)
{
    std::string infix = "1+sin)5(";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation without operator at index 6", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression5)
{
    std::string infix = "2*3.5*(1+1)2";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation expected at index 12", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression6)
{
    std::string infix = "2(*3.5*(1+1)2)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operand before opening brace at index 2", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression7)
{
    std::string infix = "2+3*()";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("empty braces at index 6", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression8)
{
    std::string infix = "2+3*(2-)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation without operator at index 8", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression9)
{
    std::string infix = "(2+3*(2-1)))";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("closing brace without opening at index 12", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression10)
{
    std::string infix = "4/1.5++1";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("two operations in a row at index 7", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression11)
{
    std::string infix = "4/1.5*(+1-2)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation after opening brace at index 8", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, good_expression1)
{
    std::string infix = "4/1.5*(sin(-1)-2)";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ("4 1.5 / 1 ~ # 2 - *", postfix.Get());
}

TEST(test_postfix_form, wrong_expression12)
{
    std::string infix = "+1+2";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("binary operation at very begining at index 1", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression13)
{
    std::string infix = "1+2-";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("binary operation at very ending at index 4", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression14)
{
    std::string infix = "1+((2-2)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("opening brace without closing at index 4", e.what());
          throw;
        }
    }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression15)
{
    std::string infix = "(1)(1)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation expected at index 4", e.what());
          throw;
        }
        }, std::invalid_argument);
}

TEST(test_postfix_form, wrong_expression16)
{
    std::string infix = "sin(1)sin(2)";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("operation expected at index 7", e.what());
          throw;
        }
        }, std::invalid_argument);
}

TEST(test_postfix_form, good_expression2)
{
    std::string infix = "1+2 ";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ(3, postfix.Calculate());
}

TEST(test_postfix_form, good_expression3)
{
    std::string infix = "1+sin (x)";
    auto postfix = Postfix(infix, stack_type::array);
    EXPECT_EQ("1 x # +", postfix.Get());
}

TEST(test_postfix_form, wrong_expression17)
{
    std::string infix = "1+sin x";
    EXPECT_THROW({
        try {
            auto postfix = Postfix(infix, stack_type::array);
        }
         catch (const std::invalid_argument& e) {
          EXPECT_STREQ("wrong sinus definition at index 7", e.what());
          throw;
        }
        }, std::invalid_argument);
}