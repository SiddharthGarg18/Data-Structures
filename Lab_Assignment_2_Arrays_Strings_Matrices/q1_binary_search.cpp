#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int linearSearch(const vector<int>& arr, int target, int& comparisons) {
    comparisons = 0;
    for (size_t i = 0; i < arr.size(); ++i) {
        ++comparisons;
        if (arr[i] == target) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int binarySearch(const vector<int>& arr, int target, int& comparisons) {
    comparisons = 0;
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        ++comparisons;
        if (arr[mid] == target) {
            return mid;
        }
        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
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
        cout << "Enter " << n << " integers (sorted for binary search): ";
        for (int i = 0; i < n; ++i) {
            if (!(cin >> arr[i])) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
        }
    }

    if (!is_sorted(arr.begin(), arr.end())) {
        sort(arr.begin(), arr.end());
        cout << "Note: Input was not sorted; sorted array to apply Binary Search.\n";
    }

    int target = 0;
    cout << "Enter target element to search: ";
    if (!(cin >> target)) {
        cout << "Error: Invalid target integer.\n";
        return 1;
    }

    int linearComps = 0;
    int binaryComps = 0;
    int linearIdx = linearSearch(arr, target, linearComps);
    int binaryIdx = binarySearch(arr, target, binaryComps);

    if (binaryIdx != -1) {
        cout << "Linear Search: Found at index " << linearIdx
             << " (" << linearComps << " comparisons)\n";
        cout << "Binary Search: Found at index " << binaryIdx
             << " (" << binaryComps << " comparisons)\n";
    } else {
        cout << "Linear Search: Not found (" << linearComps << " comparisons)\n";
        cout << "Binary Search: Not found (" << binaryComps << " comparisons)\n";
    }
    return 0;
}
