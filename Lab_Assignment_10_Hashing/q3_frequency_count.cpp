#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    string line;
    cout << "Enter integer array elements (space-separated, e.g., 2 3 2 4 3 2): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    unordered_map<int, int> freq;
    vector<int> firstAppearanceOrder;
    int val = 0;

    while (iss >> val) {
        if (freq.find(val) == freq.end()) {
            firstAppearanceOrder.push_back(val);
        }
        ++freq[val];
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        return 1;
    }

    if (firstAppearanceOrder.empty()) {
        cout << "Array is empty.\n";
        return 0;
    }

    for (int x : firstAppearanceOrder) {
        int count = freq[x];
        cout << x << " -> " << count << (count == 1 ? " time" : " times") << "\n";
    }
    return 0;
}
