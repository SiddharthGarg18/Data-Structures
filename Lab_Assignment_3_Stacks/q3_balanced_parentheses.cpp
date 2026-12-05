#include <iostream>
#include <stack>
#include <string>

using namespace std;

bool isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

/**
 * Returns true if all parentheses/brackets (), {}, [] in expr are balanced.
 */
bool hasBalancedParentheses(const string& expr) {
    stack<char> st;
    for (char ch : expr) {
        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (st.empty() || !isMatchingPair(st.top(), ch)) {
                return false;
            }
            st.pop();
        }
    }
    return st.empty();
}

int main() {
    string expr;
    cout << "Enter an expression: ";
    if (!getline(cin, expr)) {
        return 0;
    }

    if (hasBalancedParentheses(expr)) {
        cout << "Balanced\n";
    } else {
        cout << "Not Balanced\n";
    }
    return 0;
}
