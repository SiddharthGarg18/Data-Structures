#include <iostream>
#include <limits>

using namespace std;

/**
 * Fixed-capacity stack implemented using a static array.
 */
class ArrayStack {
public:
    static const int MAX_SIZE = 5;

    ArrayStack() : topIndex(-1) {}

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == MAX_SIZE - 1;
    }

    bool push(int value) {
        if (isFull()) {
            cout << "Stack Overflow! Cannot push " << value
                 << " (capacity is " << MAX_SIZE << ").\n";
            return false;
        }
        arr[++topIndex] = value;
        cout << value << " pushed onto the stack.\n";
        return true;
    }

    bool pop(int& poppedValue) {
        if (isEmpty()) {
            cout << "Stack Underflow! Stack is empty.\n";
            return false;
        }
        poppedValue = arr[topIndex--];
        cout << "Popped element: " << poppedValue << "\n";
        return true;
    }

    bool peek(int& topValue) const {
        if (isEmpty()) {
            cout << "Stack is empty! Nothing to peek.\n";
            return false;
        }
        topValue = arr[topIndex];
        cout << "Top element: " << topValue << "\n";
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack elements (top to bottom): ";
        for (int i = topIndex; i >= 0; --i) {
            cout << arr[i];
            if (i > 0) {
                cout << " -> ";
            }
        }
        cout << "\n";
    }

private:
    int arr[MAX_SIZE];
    int topIndex;
};

void printMenu() {
    cout << "\n--- Stack Operations Menu (Capacity: " << ArrayStack::MAX_SIZE << ") ---\n"
         << "1. push()\n"
         << "2. pop()\n"
         << "3. isEmpty()\n"
         << "4. isFull()\n"
         << "5. display()\n"
         << "6. peek()\n"
         << "0. Exit\n"
         << "Enter your choice: ";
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
    ArrayStack stack;
    int choice = -1;

    while (true) {
        printMenu();
        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input. Please enter a valid integer choice.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Exiting program.\n";
            break;
        }

        int value = 0;
        switch (choice) {
            case 1:
                cout << "Enter integer to push: ";
                if (readInt(value)) {
                    stack.push(value);
                } else {
                    cout << "Invalid integer value.\n";
                }
                break;
            case 2:
                stack.pop(value);
                break;
            case 3:
                cout << (stack.isEmpty() ? "Stack is empty.\n" : "Stack is not empty.\n");
                break;
            case 4:
                cout << (stack.isFull() ? "Stack is full.\n" : "Stack is not full.\n");
                break;
            case 5:
                stack.display();
                break;
            case 6:
                stack.peek(value);
                break;
            default:
                cout << "Invalid choice. Please select between 0 and 6.\n";
                break;
        }
    }

    return 0;
}
