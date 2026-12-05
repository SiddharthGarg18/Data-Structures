#include <iostream>
#include <stack>
#include <string>

using namespace std;

/**
 * Reverses the given string using a stack of characters.
 */
string reverseUsingStack(const string& input) {
    stack<char> st;
    for (char ch : input) {
        st.push(ch);
    }

    string reversed;
    reversed.reserve(input.size());
    while (!st.empty()) {
        reversed.push_back(st.top());
        st.pop();
    }
    return reversed;
}

int main() {
    string input;
    cout << "Enter a string: ";
    if (!getline(cin, input)) {
        return 0;
    }

    string reversed = reverseUsingStack(input);
    cout << "Reversed string: " << reversed << "\n";
    return 0;
}
