#include <iostream>
#include <limits>

using namespace std;

/**
 * Fixed-capacity circular queue implemented using a static array.
 */
class CircularQueue {
public:
    static const int MAX_SIZE = 5;

    CircularQueue() : frontIndex(-1), rearIndex(-1) {}

    bool isEmpty() const {
        return frontIndex == -1;
    }

    bool isFull() const {
        return (rearIndex + 1) % MAX_SIZE == frontIndex;
    }

    bool enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow! Cannot enqueue " << value
                 << " (capacity is " << MAX_SIZE << ").\n";
            return false;
        }
        if (isEmpty()) {
            frontIndex = 0;
            rearIndex = 0;
        } else {
            rearIndex = (rearIndex + 1) % MAX_SIZE;
        }
        arr[rearIndex] = value;
        cout << value << " enqueued.\n";
        return true;
    }

    bool dequeue(int& dequeuedValue) {
        if (isEmpty()) {
            cout << "Queue Underflow! Queue is empty.\n";
            return false;
        }
        dequeuedValue = arr[frontIndex];
        if (frontIndex == rearIndex) {
            frontIndex = -1;
            rearIndex = -1;
        } else {
            frontIndex = (frontIndex + 1) % MAX_SIZE;
        }
        cout << "Dequeued element: " << dequeuedValue << "\n";
        return true;
    }

    bool peek(int& frontValue) const {
        if (isEmpty()) {
            cout << "Queue is empty! Nothing to peek.\n";
            return false;
        }
        frontValue = arr[frontIndex];
        cout << "Front element: " << frontValue << "\n";
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Circular queue elements (front to rear): ";
        int i = frontIndex;
        while (true) {
            cout << arr[i];
            if (i == rearIndex) {
                break;
            }
            cout << " -> ";
            i = (i + 1) % MAX_SIZE;
        }
        cout << "\n";
    }

private:
    int arr[MAX_SIZE];
    int frontIndex;
    int rearIndex;
};

void printMenu() {
    cout << "\n--- Circular Queue Operations Menu (Capacity: "
         << CircularQueue::MAX_SIZE << ") ---\n"
         << "1. enqueue()\n"
         << "2. dequeue()\n"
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
    CircularQueue queue;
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
                cout << "Enter integer to enqueue: ";
                if (readInt(value)) {
                    queue.enqueue(value);
                } else {
                    cout << "Invalid integer value.\n";
                }
                break;
            case 2:
                queue.dequeue(value);
                break;
            case 3:
                cout << (queue.isEmpty() ? "Queue is empty.\n" : "Queue is not empty.\n");
                break;
            case 4:
                cout << (queue.isFull() ? "Queue is full.\n" : "Queue is not full.\n");
                break;
            case 5:
                queue.display();
                break;
            case 6:
                queue.peek(value);
                break;
            default:
                cout << "Invalid choice. Please select between 0 and 6.\n";
                break;
        }
    }

    return 0;
}
