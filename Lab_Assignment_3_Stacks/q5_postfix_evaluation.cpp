#include <cctype>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stack>
#include <string>

using namespace std;

bool isOperator(const string& token) {
    return token.size() == 1 &&
           (token[0] == '+' || token[0] == '-' || token[0] == '*' ||
            token[0] == '/' || token[0] == '%' || token[0] == '^');
}

bool applyOperator(double lhs, double rhs, char op, double& result, string& errorMsg) {
    switch (op) {
        case '+':
            result = lhs + rhs;
            return true;
        case '-':
            result = lhs - rhs;
            return true;
        case '*':
            result = lhs * rhs;
            return true;
        case '/':
            if (rhs == 0.0) {
                errorMsg = "Division by zero.";
                return false;
            }
            result = lhs / rhs;
            return true;
        case '%': {
            if (rhs == 0.0) {
                errorMsg = "Modulo by zero.";
                return false;
            }
            if (floor(lhs) != lhs || floor(rhs) != rhs) {
                errorMsg = "Modulo operator requires integer operands.";
                return false;
            }
            result = static_cast<double>(
                static_cast<long long>(lhs) % static_cast<long long>(rhs));
            return true;
        }
        case '^':
            result = pow(lhs, rhs);
            return true;
        default:
            errorMsg = string("Unsupported operator: ") + op;
            return false;
    }
}

bool processToken(stack<double>& st, const string& token, string& errorMsg) {
    if (isOperator(token)) {
        if (st.size() < 2) {
            errorMsg = "Insufficient operands for operator '" + token + "'.";
            return false;
        }
        double rhs = st.top();
        st.pop();
        double lhs = st.top();
        st.pop();

        double value = 0.0;
        if (!applyOperator(lhs, rhs, token[0], value, errorMsg)) {
            return false;
        }
        st.push(value);
        return true;
    }

    size_t parsedChars = 0;
    double number = 0.0;
    try {
        number = stod(token, &parsedChars);
    } catch (...) {
        errorMsg = "Invalid token '" + token + "'.";
        return false;
    }

    if (parsedChars != token.size()) {
        errorMsg = "Invalid token '" + token + "'.";
        return false;
    }

    st.push(number);
    return true;
}

/**
 * Evaluates a postfix expression.
 * Supports space-separated multi-digit numbers (e.g. "10 2 8 * + 3 -")
 * as well as compact single-digit expressions (e.g. "231*+9-").
 */
bool evaluatePostfix(const string& expr, double& result, string& errorMsg) {
    stack<double> st;
    bool hasWhitespace = false;
    for (char ch : expr) {
        if (isspace(static_cast<unsigned char>(ch))) {
            hasWhitespace = true;
            break;
        }
    }

    if (hasWhitespace) {
        istringstream iss(expr);
        string token;
        while (iss >> token) {
            if (!processToken(st, token, errorMsg)) {
                return false;
            }
        }
    } else {
        for (char ch : expr) {
            if (!processToken(st, string(1, ch), errorMsg)) {
                return false;
            }
        }
    }

    if (st.size() != 1) {
        errorMsg = "Malformed postfix expression.";
        return false;
    }

    result = st.top();
    return true;
}

int main() {
    string expr;
    cout << "Enter a postfix expression (e.g., 231*+9- or 10 2 8 * + 3 -): ";
    if (!getline(cin, expr)) {
        return 0;
    }

    double result = 0.0;
    string errorMsg;
    if (evaluatePostfix(expr, result, errorMsg)) {
        cout << "Evaluated result: " << result << "\n";
    } else {
        cout << "Error: " << errorMsg << "\n";
        return 1;
    }

    return 0;
}
