#include <iostream>
#include <vector>

using namespace std;

int findMissingLinear(const vector<int>& arr, int n) {
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] != i + 1) {
            return i + 1;
        }
    }
    return n;
}

int findMissingBinarySearch(const vector<int>& arr, int n) {
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == mid + 1) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return (low < n) ? (low + 1) : n;
}

int main() {
    int n = 0;
    cout << "Enter n (array contains n-1 sorted distinct integers in 1..n): ";
    if (!(cin >> n) || n < 2) {
        cout << "Error: n must be at least 2.\n";
        return 1;
    }

    vector<int> arr(n - 1);
    cout << "Enter " << (n - 1) << " sorted distinct integers in [1.." << n << "]: ";
    for (int i = 0; i < n - 1; ++i) {
        if (!(cin >> arr[i]) || arr[i] < 1 || arr[i] > n ||
            (i > 0 && arr[i] <= arr[i - 1])) {
            cout << "Error: Invalid sorted distinct element.\n";
            return 1;
        }
    }

    cout << "Missing number (Linear O(n)): " << findMissingLinear(arr, n) << "\n";
    cout << "Missing number (Binary Search O(log n)): "
         << findMissingBinarySearch(arr, n) << "\n";
    return 0;
}
