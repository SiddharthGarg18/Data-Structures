#include <iostream>
#include <vector>

using namespace std;

/**
 * Removes duplicate elements in place while preserving first-appearance order.
 */
void removeDuplicates(vector<int>& arr) {
    size_t uniqueCount = 0;
    for (size_t i = 0; i < arr.size(); ++i) {
        bool alreadySeen = false;
        for (size_t j = 0; j < uniqueCount; ++j) {
            if (arr[j] == arr[i]) {
                alreadySeen = true;
                break;
            }
        }
        if (!alreadySeen) {
            arr[uniqueCount++] = arr[i];
        }
    }
    arr.resize(uniqueCount);
}

int main() {
    int n = 0;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 0) {
        cout << "Error: Invalid array size.\n";
        return 1;
    }

    vector<int> arr(n);
    if (n > 0) {
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; ++i) {
            if (!(cin >> arr[i])) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
        }
    }

    removeDuplicates(arr);

    cout << "Array with unique elements: ";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << arr[i];
        if (i + 1 < arr.size()) {
            cout << " ";
        }
    }
    cout << "\n";
    return 0;
}
