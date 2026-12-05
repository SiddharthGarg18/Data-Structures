#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

bool containsDuplicates(const vector<int>& nums) {
    unordered_set<int> seen;
    for (int x : nums) {
        if (!seen.insert(x).second) {
            return true;
        }
    }
    return false;
}

int main() {
    string line;
    cout << "Enter integer array elements (space-separated, e.g., 1 2 3 1): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    vector<int> nums;
    int val = 0;
    while (iss >> val) {
        nums.push_back(val);
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        return 1;
    }

    cout << (containsDuplicates(nums) ? "true" : "false") << "\n";
    return 0;
}
