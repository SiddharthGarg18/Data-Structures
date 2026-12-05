#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

/**
 * Maintains heap property at index `idx` within prefix size `heapSize`.
 * When `isMaxHeap` is true, largest element stays at root (for increasing sort).
 * When `isMaxHeap` is false, smallest element stays at root (for decreasing sort).
 */
void heapify(vector<int>& arr, int heapSize, int idx, bool isMaxHeap) {
    int target = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heapSize && (isMaxHeap ? arr[left] > arr[target] : arr[left] < arr[target])) {
        target = left;
    }
    if (right < heapSize && (isMaxHeap ? arr[right] > arr[target] : arr[right] < arr[target])) {
        target = right;
    }

    if (target != idx) {
        swap(arr[idx], arr[target]);
        heapify(arr, heapSize, target, isMaxHeap);
    }
}

void heapSort(vector<int>& arr, bool increasing) {
    int n = static_cast<int>(arr.size());
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, n, i, increasing);
    }
    for (int i = n - 1; i > 0; --i) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0, increasing);
    }
}

void printArray(const string& label, const vector<int>& arr) {
    cout << label << ": ";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << arr[i];
        if (i + 1 < arr.size()) {
            cout << " ";
        }
    }
    cout << "\n";
}

int main() {
    int n = 0;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 0) {
        cout << "Error: Invalid array size.\n";
        return 1;
    }

    vector<int> original(n);
    if (n > 0) {
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; ++i) {
            if (!(cin >> original[i])) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
        }
    }

    int orderChoice = 0;
    cout << "Choose Heapsort order:\n"
         << "1. Increasing order\n"
         << "2. Decreasing order\n"
         << "3. Both\n"
         << "Enter choice (1-3): ";
    if (!(cin >> orderChoice) || orderChoice < 1 || orderChoice > 3) {
        cout << "Error: Invalid choice.\n";
        return 1;
    }

    if (orderChoice == 1 || orderChoice == 3) {
        vector<int> asc = original;
        heapSort(asc, true);
        printArray("Increasing order", asc);
    }
    if (orderChoice == 2 || orderChoice == 3) {
        vector<int> desc = original;
        heapSort(desc, false);
        printArray("Decreasing order", desc);
    }

    return 0;
}
