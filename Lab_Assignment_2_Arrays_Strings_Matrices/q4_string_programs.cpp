#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

bool isVowel(char ch) {
    char lower = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u';
}

bool readInt(int& value) {
    if (cin >> value) {
        return true;
    }
    if (cin.eof()) {
        return false;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

void clearLineBuffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void concatenateStrings() {
    clearLineBuffer();
    string s1, s2;
    cout << "Enter first string: ";
    if (!getline(cin, s1)) {
        return;
    }
    cout << "Enter second string: ";
    if (!getline(cin, s2)) {
        return;
    }
    cout << "Concatenated string: " << (s1 + s2) << "\n";
}

void reverseStringMenu() {
    clearLineBuffer();
    string s;
    cout << "Enter string: ";
    if (!getline(cin, s)) {
        return;
    }
    reverse(s.begin(), s.end());
    cout << "Reversed string: " << s << "\n";
}

void deleteVowelsMenu() {
    clearLineBuffer();
    string s;
    cout << "Enter string: ";
    if (!getline(cin, s)) {
        return;
    }
    string result;
    result.reserve(s.size());
    for (char ch : s) {
        if (!isVowel(ch)) {
            result.push_back(ch);
        }
    }
    cout << "String without vowels: " << result << "\n";
}

void sortStringsMenu() {
    int n = 0;
    cout << "Enter number of strings: ";
    if (!readInt(n) || n < 0) {
        cout << "Invalid count.\n";
        return;
    }
    clearLineBuffer();
    vector<string> list(n);
    for (int i = 0; i < n; ++i) {
        cout << "Enter string " << (i + 1) << ": ";
        if (!getline(cin, list[i])) {
            return;
        }
    }
    sort(list.begin(), list.end());
    cout << "Sorted strings:\n";
    for (const string& s : list) {
        cout << s << "\n";
    }
}

void uppercaseToLowercaseMenu() {
    char ch = '\0';
    cout << "Enter a character: ";
    if (!(cin >> ch)) {
        return;
    }
    char converted = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    cout << "Lowercase character: " << converted << "\n";
}

int main() {
    int choice = -1;
    while (true) {
        cout << "\n--- String Related Programs Menu ---\n"
             << "1. Concatenate two strings\n"
             << "2. Reverse a string\n"
             << "3. Delete all vowels from a string\n"
             << "4. Sort strings in alphabetical order\n"
             << "5. Convert uppercase character to lowercase\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                concatenateStrings();
                break;
            case 2:
                reverseStringMenu();
                break;
            case 3:
                deleteVowelsMenu();
                break;
            case 4:
                sortStringsMenu();
                break;
            case 5:
                uppercaseToLowercaseMenu();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 5.\n";
                break;
        }
    }
    return 0;
}
