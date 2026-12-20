#include "postfix_form.h"
#include <string>

void Postfix::infixToPostfix(std::string s) {
    postfix_.clear();
    infix_ = s;

    Stack<char>* st = nullptr;
    if (type_ == stack_type::array) {
        st = new StackArray<char>;
    }
    else if (type_ == stack_type::list) {
        st = new StackList<char>;
    }
    else {
        throw std::runtime_error("Error: unexpected type of stack");
    }

    auto isKnown = [](const char& c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' ||
                c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')' || c == ' ' || c == '\t';
    };

    auto isOperand = [] (const char& c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.';
    };
    auto isLetter = [] (const char& c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    };
    auto isDigit = [] (const char& c) {
        return c >= '0' && c <= '9';
    };
    
    try {
        bool isUnary = true;
        int braces = 0;
        int lastOpenBraceIndex = 0;
        bool isPrevOperation = false;
        bool isPrevOpenBrace = false;
        bool isPrevClosingBrace = false;
        bool isPrevOperand = false;
        bool isOperationExpexted = false;
        bool isOpenBraceExpected = false;
        for (int i = 0; i < s.length(); i++) {
            char c = s[i];
            if (!isKnown(c)) {
                throw std::invalid_argument("unknown symbol at index " + std::to_string(i + 1));
            }
            if (c == ' ' || c == '\t') {
                continue;
            }

            if (isOperand(c)) {
                if (isOperationExpexted) {
                    throw std::invalid_argument("operation expected at index " + std::to_string(i + 1));
                }
                if (isOpenBraceExpected) {
                    throw std::invalid_argument("wrong sinus definition at index " + std::to_string(i + 1));
                }
                if (c == '.') {
                    throw std::invalid_argument("operand begins with dot at index " + std::to_string(i + 1));
                }
                std::string operand;
                bool isNum = isDigit(c);
                int dotCount = 0;
                while (i < s.length() && isOperand(s[i])) {
                    if (!isKnown(s[i])) {
                        throw std::invalid_argument("unknown symbol at index " + std::to_string(i + 1));
                    }
                    if(s[i] == ' ' || s[i] == '\t') {
                        ++i;
                        break;
                    }
                    if (isNum) {
                        if (s[i] == '.') {
                            dotCount++;
                            if (dotCount > 1) {
                                throw std::invalid_argument("two dots in operand at index " + std::to_string(i + 1));
                            }
                        }
                        else if (isLetter(s[i])) {
                            throw std::invalid_argument("letter after digit in operand at index " + std::to_string(i + 1));
                        }
                    }
                    else {
                        if (s[i] == '.') {
                            throw std::invalid_argument("dot in letter operand at index " + std::to_string(i + 1));
                        }
                    }
                    operand += s[i];
                    ++i;
                }
                --i;
                if (i >= 0 && s[i] == '.') {
                    throw std::invalid_argument("dot at the end of operand at index " + std::to_string(i + 1));
                }
                if (operand.compare("sin") == 0) {
                    st->push('#');
                    isUnary = true;
                    isPrevOperation = true;
                    isPrevOperand = false;
                    isPrevOpenBrace = false;
                    isPrevClosingBrace = false;
                    isOperationExpexted = false;
                    isOpenBraceExpected = true;
                    if (i == s.length() - 1) {
                        throw std::invalid_argument("wrong sinus definition at index " + std::to_string(i + 1));
                    }
                    continue;
                }
                if (isPrevClosingBrace) {
                    throw std::invalid_argument("operand after closing brace at index " + std::to_string(i + 1));
                }
                isPrevOperand = true;
                isPrevOpenBrace = false;
                isPrevClosingBrace = false;
                isPrevOperation = false;
                isOperationExpexted = true;
                isOpenBraceExpected = false;
                postfix_.push_back(operand);
                isUnary = false;
            }
            else if (c == '(') {
                if (isPrevOperand) {
                    throw std::invalid_argument("operand before opening brace at index " + std::to_string(i + 1));
                }
                if (isOperationExpexted) {
                    throw std::invalid_argument("operation expected at index " + std::to_string(i + 1));
                }
                lastOpenBraceIndex = i;
                braces++;
                st->push('(');
                isUnary = true;
                isPrevOpenBrace = true;
                isPrevClosingBrace = false;
                isPrevOperation = false;
                isPrevOperand = false;
                isOperationExpexted = false;
                isOpenBraceExpected = false;
            }
            else if (c == ')') {
                if (isPrevOpenBrace) {
                    throw std::invalid_argument("empty braces at index " + std::to_string(i + 1));
                }
                if (isPrevOperation) {
                    throw std::invalid_argument("operation without operator at index " + std::to_string(i + 1));
                }
                if (isOpenBraceExpected) {
                    throw std::invalid_argument("wrong sinus defenition at index " + std::to_string(i + 1));
                }
                isPrevOpenBrace = false;
                isPrevOperation = false;
                isPrevOperand = false;
                isPrevClosingBrace = true;
                isOpenBraceExpected = false;
                braces--;
                if (braces < 0) {
                    throw std::invalid_argument("closing brace without opening at index " + std::to_string(i + 1));
                }
                while (st->top() != '(') {
                    postfix_.push_back(std::string{ st->top() });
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
                    throw std::invalid_argument("two operations in a row at index " + std::to_string(i + 1));
                }
                if (isPrevOpenBrace && c != '-') {
                    throw std::invalid_argument("operation after opening brace at index " + std::to_string(i + 1));
                }
                if (isOpenBraceExpected) {
                    throw std::invalid_argument("wrong sinus defenition at index " + std::to_string(i + 1));
                }
                if (i == 0 && c != '-') {
                    throw std::invalid_argument("binary operation at very begining at index " + std::to_string(i + 1));
                }
                if (i == s.length() - 1) {
                    throw std::invalid_argument("binary operation at very ending at index " + std::to_string(i + 1));
                }
                isPrevOpenBrace = false;
                isPrevClosingBrace = false;
                isPrevOperand = false;
                isPrevOperation = true;
                isOperationExpexted = false;
                isOpenBraceExpected = false;
                char oper = c;
                if (c == '-' && isUnary) {
                    oper = '~';
                }
                while (!st->empty() && prec(oper) <= prec(st->top())) {
                    postfix_.push_back(std::string{ st->top() });
                    st->pop();
                }
                st->push(oper);
                isUnary = true;
            }
        }

        if (braces > 0) {
            throw std::invalid_argument("opening brace without closing at index " + std::to_string(lastOpenBraceIndex + 1));
        }

        while (!st->empty()) {
            postfix_.push_back(std::string{ st->top() });
            st->pop();
        }
    }
    catch (...) {
        delete st;
        throw;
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
        if (std::abs(num2) < 1e-12) {
            throw std::runtime_error("Error: division by zero");
        }
        double result = num1 / num2;
        if (!std::isfinite(result)) {
            throw std::runtime_error("Error: infinite division result");
        }
        return result;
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

    for (int i = 0; i < postfix_.size(); ++i) {
        str_postfix += postfix_[i];
        if (i != postfix_.size() - 1) {
            str_postfix += ' ';
        }
    }
    return str_postfix;
}

std::string Postfix::GetInfix() {
    return infix_;
}

double Postfix::Calculate(std::unordered_map<std::string, double> operands) {
    Stack<double>* order = nullptr;
    if (type_ == stack_type::array) {
        order = new StackArray<double>;
    }
    else if (type_ == stack_type::list) {
        order = new StackList<double>;
    }
    else {
        throw std::runtime_error("Error: unexpected type of stack");
    }

    double res = 0;
    try {
        for (size_t i = 0; i < postfix_.size(); i++) {
            if (!isOperation(postfix_[i])) {
                double num;
                auto it = operands.find(postfix_[i]);
                if (it == operands.end()) {
                    try {
                        num = std::stod(postfix_[i]);
                    }
                    catch (...) {
                        double fromCns;
                        std::cout << "Enter value for " << postfix_[i] << ": ";
                        if (!(std::cin >> fromCns)) {
                            throw std::invalid_argument("Invalid number entered for variable " + postfix_[i]);
                        }
                        num = fromCns;
                        operands[postfix_[i]] = fromCns;
                    }
                }
                else {
                    num = it->second;
                }
                order->push(num);
            }
            else {
                if (order->empty()) {
                    throw std::runtime_error("Error: not enough operands for operation");
                }
                double a = order->top();
                order->pop();
                if (postfix_[i] == "#" || postfix_[i] == "~") {
                    order->push(do_operation(a, a, postfix_[i]));
                    continue;
                }
                if (order->empty()) {
                    throw std::runtime_error("Error: not enough operands for operation");
                }
                double b = order->top();
                order->pop();
                order->push(do_operation(b, a, postfix_[i]));
            }
        }

        if (!order->empty())
            res = order->top();
        else {
            throw std::runtime_error("Calculation error: invalid expression");
        }
        order->pop();
        if (!order->empty()) {
            throw std::runtime_error("Calculation error: invalid expression");
        }
    }
    catch (...) {
        delete order;
        throw;
    }

    delete order;
    return res;
}
