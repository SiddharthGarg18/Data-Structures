#include <cctype>
#include <iostream>
#include <stack>
#include <string>

using namespace std;

int precedence(char op) {
    if (op == '^') {
        return 3;
    }
    if (op == '*' || op == '/' || op == '%') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^';
}

bool isRightAssociative(char op) {
    return op == '^';
}

/**
 * Converts an infix expression (single-character operands) into postfix form.
 * Returns false and sets errorMsg if mismatched parentheses or invalid symbols appear.
 */
bool infixToPostfix(const string& infix, string& postfix, string& errorMsg) {
    stack<char> st;
    postfix.clear();

    for (char ch : infix) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (isspace(uch)) {
            continue;
        }

        if (isalnum(uch)) {
            postfix.push_back(ch);
        } else if (ch == '(') {
            st.push(ch);
        } else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix.push_back(st.top());
                st.pop();
            }
            if (st.empty()) {
                errorMsg = "Mismatched closing parenthesis ')'.";
                return false;
            }
            st.pop();
        } else if (isOperator(ch)) {
            while (!st.empty() && st.top() != '(') {
                int topPrec = precedence(st.top());
                int curPrec = precedence(ch);
                if (topPrec > curPrec || (topPrec == curPrec && !isRightAssociative(ch))) {
                    postfix.push_back(st.top());
                    st.pop();
                } else {
                    break;
                }
            }
            st.push(ch);
        } else {
            errorMsg = string("Unsupported character in expression: '") + ch + "'";
            return false;
        }
    }

    while (!st.empty()) {
        if (st.top() == '(') {
            errorMsg = "Mismatched opening parenthesis '('.";
            return false;
        }
        postfix.push_back(st.top());
        st.pop();
    }

    return true;
}

int main() {
    string infix;
    cout << "Enter an infix expression: ";
    if (!getline(cin, infix)) {
        return 0;
    }

    string postfix;
    string errorMsg;
    if (infixToPostfix(infix, postfix, errorMsg)) {
        cout << "Postfix expression: " << postfix << "\n";
    } else {
        cout << "Error: " << errorMsg << "\n";
        return 1;
    }

    return 0;
}
