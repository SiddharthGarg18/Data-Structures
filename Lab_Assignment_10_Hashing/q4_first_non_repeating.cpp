#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

bool findFirstNonRepeating(const vector<int>& nums, int& result) {
    unordered_map<int, int> freq;
    for (int x : nums) {
        ++freq[x];
    }
    for (int x : nums) {
        if (freq[x] == 1) {
            result = x;
            return true;
        }
    }
    return false;
}

int main() {
    string line;
    cout << "Enter integer array elements (space-separated, e.g., 4 5 1 2 0 4): ";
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

    int answer = 0;
    if (findFirstNonRepeating(nums, answer)) {
        cout << answer << "\n";
    } else {
        cout << "No non-repeating element found.\n";
    }
    return 0;
}
