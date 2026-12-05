#include <iostream>
#include <vector>

using namespace std;

long long mergeAndCount(vector<double>& arr, int left, int mid, int right) {
    vector<double> leftPart(arr.begin() + left, arr.begin() + mid + 1);
    vector<double> rightPart(arr.begin() + mid + 1, arr.begin() + right + 1);

    size_t i = 0;
    size_t j = 0;
    int k = left;
    long long inversions = 0;

    while (i < leftPart.size() && j < rightPart.size()) {
        if (leftPart[i] <= rightPart[j]) {
            arr[k++] = leftPart[i++];
        } else {
            arr[k++] = rightPart[j++];
            inversions += static_cast<long long>(leftPart.size() - i);
        }
    }
    while (i < leftPart.size()) {
        arr[k++] = leftPart[i++];
    }
    while (j < rightPart.size()) {
        arr[k++] = rightPart[j++];
    }
    return inversions;
}

long long countInversionsRec(vector<double>& arr, int left, int right) {
    if (left >= right) {
        return 0;
    }
    int mid = left + (right - left) / 2;
    long long count = 0;
    count += countInversionsRec(arr, left, mid);
    count += countInversionsRec(arr, mid + 1, right);
    count += mergeAndCount(arr, left, mid, right);
    return count;
}

int main() {
    int n = 0;
    cout << "Enter number of elements: ";
    if (!(cin >> n) || n < 0) {
        cout << "Error: Invalid array size.\n";
        return 1;
    }

    vector<double> arr(n);
    if (n > 0) {
        cout << "Enter " << n << " real numbers: ";
        for (int i = 0; i < n; ++i) {
            if (!(cin >> arr[i])) {
                cout << "Error: Invalid number input.\n";
                return 1;
            }
        }
    }

    long long totalInversions = (n > 1) ? countInversionsRec(arr, 0, n - 1) : 0;
    cout << "Number of inversions: " << totalInversions << "\n";
    return 0;
}
