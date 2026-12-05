#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

bool readIntLine(vector<int>& out) {
    string line;
    if (!getline(cin, line)) {
        return false;
    }
    istringstream iss(line);
    int val = 0;
    out.clear();
    while (iss >> val) {
        out.push_back(val);
    }
    return iss.eof();
}

vector<int> findCommonElements(const vector<int>& a, const vector<int>& b) {
    unordered_set<int> setA(a.begin(), a.end());
    vector<int> common;
    for (int x : b) {
        if (setA.erase(x) > 0) {
            common.push_back(x);
        }
    }
    return common;
}

int main() {
    vector<int> a;
    vector<int> b;

    cout << "Enter elements of array A (space-separated, e.g., 1 2 3 4): ";
    if (!readIntLine(a)) {
        cout << "Error: Invalid integer in array A.\n";
        return 1;
    }

    cout << "Enter elements of array B (space-separated, e.g., 3 4 5 6): ";
    if (!readIntLine(b)) {
        cout << "Error: Invalid integer in array B.\n";
        return 1;
    }

    vector<int> common = findCommonElements(a, b);
    if (common.empty()) {
        cout << "No common elements.\n";
        return 0;
    }

    for (size_t i = 0; i < common.size(); ++i) {
        cout << common[i];
        if (i + 1 < common.size()) {
            cout << ", ";
        }
    }
    cout << "\n";
    return 0;
}
