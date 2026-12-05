#include <iostream>
#include <limits>

using namespace std;

class ArrayManager {
public:
    static const int MAX_SIZE = 100;

    ArrayManager() : size(0) {}

    bool create(int n) {
        if (n < 0 || n > MAX_SIZE) {
            cout << "Invalid size. Must be between 0 and " << MAX_SIZE << ".\n";
            return false;
        }
        size = n;
        if (n > 0) {
            cout << "Enter " << n << " integers: ";
            for (int i = 0; i < n; ++i) {
                if (!(cin >> arr[i])) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    size = i;
                    cout << "Invalid input; created array with " << size << " elements.\n";
                    return false;
                }
            }
        }
        cout << "Array created with " << size << " elements.\n";
        return true;
    }

    void display() const {
        if (size == 0) {
            cout << "Array is empty.\n";
            return;
        }
        cout << "Array elements: ";
        for (int i = 0; i < size; ++i) {
            cout << arr[i];
            if (i + 1 < size) {
                cout << " ";
            }
        }
        cout << "\n";
    }

    bool insertAt(int pos1Based, int value) {
        if (size >= MAX_SIZE) {
            cout << "Array is full! Cannot insert.\n";
            return false;
        }
        if (pos1Based < 1 || pos1Based > size + 1) {
            cout << "Invalid position. Valid range is 1 to " << size + 1 << ".\n";
            return false;
        }
        int idx = pos1Based - 1;
        for (int i = size; i > idx; --i) {
            arr[i] = arr[i - 1];
        }
        arr[idx] = value;
        ++size;
        cout << "Inserted " << value << " at position " << pos1Based << ".\n";
        return true;
    }

    bool deleteAt(int pos1Based) {
        if (size == 0) {
            cout << "Array is empty! Cannot delete.\n";
            return false;
        }
        if (pos1Based < 1 || pos1Based > size) {
            cout << "Invalid position. Valid range is 1 to " << size << ".\n";
            return false;
        }
        int idx = pos1Based - 1;
        int removed = arr[idx];
        for (int i = idx; i < size - 1; ++i) {
            arr[i] = arr[i + 1];
        }
        --size;
        cout << "Deleted element " << removed << " from position " << pos1Based << ".\n";
        return true;
    }

    void linearSearch(int target) const {
        for (int i = 0; i < size; ++i) {
            if (arr[i] == target) {
                cout << "Element " << target << " found at position " << (i + 1)
                     << " (index " << i << ").\n";
                return;
            }
        }
        cout << "Element " << target << " not found.\n";
    }

    int currentSize() const {
        return size;
    }

private:
    int arr[MAX_SIZE];
    int size;
};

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
    ArrayManager manager;
    int choice = -1;

    while (true) {
        cout << "\n------ MENU ------\n"
             << "1. CREATE\n"
             << "2. DISPLAY\n"
             << "3. INSERT\n"
             << "4. DELETE\n"
             << "5. LINEAR SEARCH\n"
             << "6. EXIT\n"
             << "Enter your choice: ";

        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input.\n";
            continue;
        }

        if (choice == 6) {
            cout << "Exiting program.\n";
            break;
        }

        int n = 0;
        int pos = 0;
        int val = 0;
        switch (choice) {
            case 1:
                cout << "Enter number of elements: ";
                if (readInt(n)) {
                    manager.create(n);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                manager.display();
                break;
            case 3:
                cout << "Enter position (1 to " << manager.currentSize() + 1 << ") and value: ";
                if (readInt(pos) && readInt(val)) {
                    manager.insertAt(pos, val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 4:
                cout << "Enter position to delete (1 to " << manager.currentSize() << "): ";
                if (readInt(pos)) {
                    manager.deleteAt(pos);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 5:
                cout << "Enter element to search: ";
                if (readInt(val)) {
                    manager.linearSearch(val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            default:
                cout << "Invalid choice. Select between 1 and 6.\n";
                break;
        }
    }

    return 0;
}
