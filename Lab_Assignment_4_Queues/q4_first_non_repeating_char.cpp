#include <cctype>
#include <iostream>
#include <queue>
#include <string>

using namespace std;

/**
 * Processes each non-whitespace character in stream as a running stream and
 * prints the first non-repeating character at each step (or "-1" if none).
 */
void printFirstNonRepeatingStream(const string& input) {
    int freq[256] = {0};
    queue<char> q;
    bool printedAny = false;

    for (char ch : input) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (isspace(uch)) {
            continue;
        }

        ++freq[uch];
        q.push(ch);

        while (!q.empty() && freq[static_cast<unsigned char>(q.front())] > 1) {
            q.pop();
        }

        if (printedAny) {
            cout << " ";
        }
        printedAny = true;

        if (q.empty()) {
            cout << -1;
        } else {
            cout << q.front();
        }
    }
    cout << "\n";
}

int main() {
    string input;
    cout << "Enter characters (e.g., a a b c): ";
    if (!getline(cin, input)) {
        return 0;
    }

    cout << "First non-repeating stream: ";
    printFirstNonRepeatingStream(input);
    return 0;
}
