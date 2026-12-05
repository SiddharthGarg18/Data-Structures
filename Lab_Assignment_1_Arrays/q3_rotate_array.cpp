#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void reverseRange(vector<int>& arr, size_t left, size_t right) {
    while (left < right) {
        swap(arr[left], arr[right]);
        ++left;
        --right;
    }
}

void rotateLeft(vector<int>& arr, size_t k) {
    if (arr.empty()) {
        return;
    }
    k %= arr.size();
    if (k == 0) {
        return;
    }
    reverseRange(arr, 0, k - 1);
    reverseRange(arr, k, arr.size() - 1);
    reverseRange(arr, 0, arr.size() - 1);
}

void rotateRight(vector<int>& arr, size_t k) {
    if (arr.empty()) {
        return;
    }
    k %= arr.size();
    if (k == 0) {
        return;
    }
    rotateLeft(arr, arr.size() - k);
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

    long long k = 0;
    cout << "Enter rotation count K (K >= 0): ";
    if (!(cin >> k) || k < 0) {
        cout << "Error: Invalid rotation count.\n";
        return 1;
    }

    size_t shift = arr.empty() ? 0 : static_cast<size_t>(k % static_cast<long long>(arr.size()));
    vector<int> leftRotated = arr;
    vector<int> rightRotated = arr;

    rotateLeft(leftRotated, shift);
    rotateRight(rightRotated, shift);

    printArray("Left rotation", leftRotated);
    printArray("Right rotation", rightRotated);
    return 0;
}
