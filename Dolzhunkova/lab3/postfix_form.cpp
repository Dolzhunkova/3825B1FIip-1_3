#include "postfix_form.h"
#include <string>

void Postfix::infixToPostfix(std::string s) {
    Stack<char>* st;
    if (type_ == stack_type::array) {
        st = new StackArray<char>;
    } else if (type_ == stack_type::list) {
        st = new StackList<char>;
    }

    auto isKnown = [](const char& c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' ||
                c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')';
    };

    auto isOperand = [] (const char& c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.';
    };

    bool isUnary = true;
    int braces = 0;
    int lastOpenBraceIndex = 0;
    bool isPrevOperation = false;
    bool isPrevOpenBrace = false;
    bool isPrevClosingBrace = false;
    bool isPrevOperand = false;
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];
        if (!isKnown(c)) {
            throw std::invalid_argument("unknown symbol at index " + std::to_string(i+1));
        }

        if (isOperand(c)) {
            if (c == '.') {
                throw std::invalid_argument("operand begins with dot at index " + std::to_string(i+1));
            }
            std::string operand;
            int dotCount = 0;
            while (isOperand(s[i]) && i < s.length()) {
                if (s[i] == '.') {
                    dotCount++;
                    if (dotCount > 1) {
                        throw std::invalid_argument("two dots in operand at index " + std::to_string(i+1));
                    }
                }
                operand += s[i];
                ++i;
            }
            --i;
            if (operand.compare("sin") == 0) {
                st->push('#');
                isUnary = true;
                isPrevOperation = true;
                isPrevOperand = false;
                isPrevOpenBrace = false;
                isPrevClosingBrace = false;
                if (i == s.length() - 1 || s[i+1] != '(') {
                    throw std::invalid_argument("wrong sinus definition at index " + std::to_string(i+1));
                }
                continue;
            }
            if (isPrevClosingBrace) {
                throw std::invalid_argument("operand after closing brace at index " + std::to_string(i+1));
            }
            isPrevOperand = true;
            isPrevOpenBrace = false;
            isPrevClosingBrace = false;
            isPrevOperation = false;
            postfix_.push_back(operand);
            isUnary = false;
        }
        else if (c == '(') {
            if (isPrevOperand) {
                throw std::invalid_argument("operand before opening brace at index " + std::to_string(i));
            }
            lastOpenBraceIndex = i;
            braces++;
            st->push('(');
            isUnary = true;
            isPrevOpenBrace = true;
            isPrevClosingBrace = false;
            isPrevOperation = false;
            isPrevOperand = false;
        }
        else if (c == ')') {
            if (isPrevOpenBrace) {
                throw std::invalid_argument("empty braces at index " + std::to_string(i+1));
            }
            if (isPrevOperation) {
                throw std::invalid_argument("operation without operator at index " + std::to_string(i));
            }
            isPrevOpenBrace = false;
            isPrevOperation = false;
            isPrevOperand = false;
            isPrevClosingBrace = true;
            braces--;
            if (braces < 0) {
                throw std::invalid_argument("closing brace without opening at index " + std::to_string(i+1));
            }
            while (st->top() != '(') {
                postfix_.push_back(std::string{st->top()});
                st->pop();
            }
            st->pop();
            if (!st->empty() && st->top() == '#') {
                postfix_.push_back(std::string{ st->top() });
                st->pop();
            }
            isUnary = false;
        }
        else {
            if (isPrevOperation) {
                throw std::invalid_argument("two operations in a row at index " + std::to_string(i+1));
            }
            if (isPrevOpenBrace && c != '-') {
                throw std::invalid_argument("operation after opening brace at index " + std::to_string(i+1));
            }
            if (i == 0 && c != '-') {
                throw std::invalid_argument("binary operation at very begining at index " + std::to_string(i+1));
            }
            if (i == s.length() - 1) {
                throw std::invalid_argument("binary operation at very ending at index " + std::to_string(i+1));
            }
            isPrevOpenBrace = false;
            isPrevClosingBrace = false;
            isPrevOperand = false;
            isPrevOperation = true;
            char oper = c;
            if (c == '-' && isUnary) {
                oper = '~';
            }
            while (!st->empty() && prec(oper) <= prec(st->top())) {
                postfix_.push_back(std::string{st->top()});
                st->pop();
            }
            st->push(oper);
            isUnary = true;
        }
    }

    if (braces > 0) {
        throw std::invalid_argument("opening brace without closing at index " + std::to_string(lastOpenBraceIndex+1));
    }

    while (!st->empty()) {
        postfix_.push_back(std::string{st->top()});
        st->pop();
    }

    delete st;
}

int Postfix::prec(char c) {
    if (c == '~')
        return 4;
    else if (c == '#')
        return 3;
    else if (c == '/' || c == '*')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return -1;
}

double Postfix::do_operation(double num1, double num2, std::string& operation) {
    if (operation == "+") {
        return num1 + num2;
    } else if (operation == "-") {
        return num1 - num2;
    } else if (operation == "*") {
        return num1 * num2;
    } else if (operation == "/") {
        return num1 / num2;
    } else if (operation == "~") {
        return -num1;
    } else if (operation == "#") {
        return sin(num1);
    }
    return 0;
}

bool Postfix::isOperation(std::string& symbol) {
    if (symbol == "+" || 
        symbol == "-" ||
        symbol == "*" ||
        symbol == "/" ||
        symbol == "~" ||
        symbol == "#") {
        return true;
    }
    return false;
}

Postfix::Postfix(std::string& infix, enum stack_type type) {
    type_ = type;
    infix_ = infix;
    infixToPostfix(infix);
}

std::string Postfix::Get() {
    std::string str_postfix;
    for (auto x : postfix_) {
        str_postfix += x;
    }
    return str_postfix;
}

std::string Postfix::GetInfix() {
    return infix_;
}

double Postfix::Calculate(std::unordered_map<std::string, int> operands) {
    Stack<std::string>* order;
    if (type_ == stack_type::array) {
        order = new StackArray<std::string>;
    } else if (type_ == stack_type::list) {
        order = new StackList<std::string>;
    }

    for (size_t i = 0; i < postfix_.size(); i++) {
        if (!isOperation(postfix_[i])) {
            double num;
            if (operands.find(postfix_[i]) == operands.end()) {
                num = std::stod(postfix_[i]);
            }
            else {
                num = operands[postfix_[i]];
            }
            order->push(std::to_string(num));
        }
        else {
            double a = std::stod(order->top());
            order->pop();
            if (postfix_[i] == "#" || postfix_[i] == "~") {
                order->push(std::to_string(do_operation(a, a, postfix_[i])));
                continue;
            }
            double b = std::stod(order->top());
            order->pop();
            order->push(std::to_string(do_operation(b, a, postfix_[i])));
        }
    }

    double res = 0;
    if (!order->empty()) 
        res = std::stod(order->top());
    delete order;
    return res; 
}
