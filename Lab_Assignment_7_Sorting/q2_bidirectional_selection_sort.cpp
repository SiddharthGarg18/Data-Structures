#include <iostream>
#include <utility>
#include <vector>

using namespace std;

/**
 * Bidirectional selection sort: places both the minimum at the left boundary
 * and the maximum at the right boundary during each pass.
 */
void bidirectionalSelectionSort(vector<int>& arr) {
    int left = 0;
    int right = static_cast<int>(arr.size()) - 1;

    while (left < right) {
        int minIdx = left;
        int maxIdx = left;

        for (int i = left + 1; i <= right; ++i) {
            if (arr[i] < arr[minIdx]) {
                minIdx = i;
            }
            if (arr[i] > arr[maxIdx]) {
                maxIdx = i;
            }
        }

        swap(arr[left], arr[minIdx]);

        // If the maximum element was at `left`, swapping moved it to `minIdx`.
        if (maxIdx == left) {
            maxIdx = minIdx;
        }

        swap(arr[right], arr[maxIdx]);
        ++left;
        --right;
    }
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

    bidirectionalSelectionSort(arr);

    cout << "Sorted array: ";
    for (int i = 0; i < n; ++i) {
        cout << arr[i];
        if (i + 1 < n) {
            cout << " ";
        }
    }
    cout << "\n";
    return 0;
}
