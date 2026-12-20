#include "stack.h"

#include <iostream>
#include <vector>
#include <cmath>
#include <unordered_map>

class Postfix {
    std::string infix_;
    std::vector<std::string> postfix_;
    enum stack_type type_;

    void infixToPostfix(std::string s);
    int prec(char c);
    double do_operation(double num1, double num2, std::string& operation);
    bool isOperation(std::string& symbol);

public:

    Postfix(std::string& infix, enum stack_type type = stack_type::array);
    std::string Get();
    std::string GetInfix();
    double Calculate(std::unordered_map<std::string, double> operands = {});
};

