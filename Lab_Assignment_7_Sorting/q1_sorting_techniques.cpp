#include <iostream>
#include <limits>
#include <string>
#include <utility>
#include <vector>

using namespace std;

void selectionSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
        }
    }
}

void insertionSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void bubbleSort(vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void mergeRanges(vector<int>& arr, int left, int mid, int right) {
    vector<int> leftPart(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> rightPart(arr.begin() + mid + 1, arr.begin() + right + 1);

    size_t i = 0;
    size_t j = 0;
    int k = left;

    while (i < leftPart.size() && j < rightPart.size()) {
        if (leftPart[i] <= rightPart[j]) {
            arr[k++] = leftPart[i++];
        } else {
            arr[k++] = rightPart[j++];
        }
    }
    while (i < leftPart.size()) {
        arr[k++] = leftPart[i++];
    }
    while (j < rightPart.size()) {
        arr[k++] = rightPart[j++];
    }
}

void mergeSortHelper(vector<int>& arr, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, left, mid);
    mergeSortHelper(arr, mid + 1, right);
    mergeRanges(arr, left, mid, right);
}

void mergeSort(vector<int>& arr) {
    if (!arr.empty()) {
        mergeSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

int partitionRange(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortHelper(vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }
    int pivotIndex = partitionRange(arr, low, high);
    quickSortHelper(arr, low, pivotIndex - 1);
    quickSortHelper(arr, pivotIndex + 1, high);
}

void quickSort(vector<int>& arr) {
    if (!arr.empty()) {
        quickSortHelper(arr, 0, static_cast<int>(arr.size()) - 1);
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

bool readInt(int& value) {
    if (cin >> value) {
        return true;
    }
    if (cin.eof()) {
        return false;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

int main() {
    int n = 0;
    cout << "Enter number of elements: ";
    if (!readInt(n) || n < 0) {
        cout << "Error: Invalid array size.\n";
        return 1;
    }

    vector<int> original(n);
    if (n > 0) {
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; ++i) {
            if (!readInt(original[i])) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
        }
    }

    typedef void (*SortFn)(vector<int>&);
    struct SortOption {
        const char* name;
        SortFn fn;
    };

    const SortOption options[] = {
        {"Selection Sort", selectionSort},
        {"Insertion Sort", insertionSort},
        {"Bubble Sort", bubbleSort},
        {"Merge Sort", mergeSort},
        {"Quick Sort", quickSort}
    };

    int choice = -1;
    while (true) {
        cout << "\n--- Sorting Techniques Menu ---\n"
             << "1. Selection Sort\n"
             << "2. Insertion Sort\n"
             << "3. Bubble Sort\n"
             << "4. Merge Sort\n"
             << "5. Quick Sort\n"
             << "6. Run All Sorts\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting.\n";
            break;
        }
        if (choice >= 1 && choice <= 5) {
            vector<int> copy = original;
            options[choice - 1].fn(copy);
            printArray(options[choice - 1].name, copy);
        } else if (choice == 6) {
            for (const SortOption& opt : options) {
                vector<int> copy = original;
                opt.fn(copy);
                printArray(opt.name, copy);
            }
        } else {
            cout << "Invalid choice. Select between 0 and 6.\n";
        }
    }

    return 0;
}
