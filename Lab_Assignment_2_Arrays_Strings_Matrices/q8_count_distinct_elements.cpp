#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
    int n = 0;
    cout << "Enter length of array n: ";
    if (!(cin >> n) || n < 0) {
        cout << "Error: Invalid array length.\n";
        return 1;
    }

    unordered_set<int> distinctElements;
    if (n > 0) {
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; ++i) {
            int val = 0;
            if (!(cin >> val)) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
            distinctElements.insert(val);
        }
    }

    cout << "Total distinct elements: " << distinctElements.size() << "\n";
    return 0;
}
