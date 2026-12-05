#include <iostream>
#include <limits>
#include <queue>

using namespace std;

class StackInterface {
public:
    virtual ~StackInterface() = default;
    virtual void push(int value) = 0;
    virtual bool pop(int& poppedValue) = 0;
    virtual bool peek(int& topValue) const = 0;
    virtual bool isEmpty() const = 0;
    virtual void display() const = 0;
};

void displayQueueAsStack(queue<int> copy) {
    if (copy.empty()) {
        cout << "Stack is empty.\n";
        return;
    }
    cout << "Stack elements (top to bottom): ";
    while (!copy.empty()) {
        cout << copy.front();
        copy.pop();
        if (!copy.empty()) {
            cout << " -> ";
        }
    }
    cout << "\n";
}

/**
 * (a) Stack implemented using two queues (push is O(n), pop/peek are O(1)).
 */
class StackUsingTwoQueues : public StackInterface {
public:
    void push(int value) override {
        q2.push(value);
        while (!q1.empty()) {
            q2.push(q1.front());
            q1.pop();
        }
        q1.swap(q2);
        cout << value << " pushed onto the stack.\n";
    }

    bool pop(int& poppedValue) override {
        if (q1.empty()) {
            cout << "Stack Underflow! Stack is empty.\n";
            return false;
        }
        poppedValue = q1.front();
        q1.pop();
        cout << "Popped element: " << poppedValue << "\n";
        return true;
    }

    bool peek(int& topValue) const override {
        if (q1.empty()) {
            cout << "Stack is empty! Nothing to peek.\n";
            return false;
        }
        topValue = q1.front();
        cout << "Top element: " << topValue << "\n";
        return true;
    }

    bool isEmpty() const override {
        return q1.empty();
    }

    void display() const override {
        displayQueueAsStack(q1);
    }

private:
    queue<int> q1;
    queue<int> q2;
};

/**
 * (b) Stack implemented using a single queue (push rotates previous elements).
 */
class StackUsingOneQueue : public StackInterface {
public:
    void push(int value) override {
        size_t count = q.size();
        q.push(value);
        for (size_t i = 0; i < count; ++i) {
            q.push(q.front());
            q.pop();
        }
        cout << value << " pushed onto the stack.\n";
    }

    bool pop(int& poppedValue) override {
        if (q.empty()) {
            cout << "Stack Underflow! Stack is empty.\n";
            return false;
        }
        poppedValue = q.front();
        q.pop();
        cout << "Popped element: " << poppedValue << "\n";
        return true;
    }

    bool peek(int& topValue) const override {
        if (q.empty()) {
            cout << "Stack is empty! Nothing to peek.\n";
            return false;
        }
        topValue = q.front();
        cout << "Top element: " << topValue << "\n";
        return true;
    }

    bool isEmpty() const override {
        return q.empty();
    }

    void display() const override {
        displayQueueAsStack(q);
    }

private:
    queue<int> q;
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

void runStackMenu(StackInterface& stack, const string& label) {
    int choice = -1;
    while (true) {
        cout << "\n--- " << label << " ---\n"
             << "1. push()\n"
             << "2. pop()\n"
             << "3. peek()\n"
             << "4. isEmpty()\n"
             << "5. display()\n"
             << "0. Exit\n"
             << "Enter your choice: ";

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
                stack.peek(value);
                break;
            case 4:
                cout << (stack.isEmpty() ? "Stack is empty.\n" : "Stack is not empty.\n");
                break;
            case 5:
                stack.display();
                break;
            default:
                cout << "Invalid choice. Please select between 0 and 5.\n";
                break;
        }
    }
}

int main() {
    int mode = 0;
    while (true) {
        cout << "Choose Stack implementation:\n"
             << "1. Using Two Queues\n"
             << "2. Using One Queue\n"
             << "Enter choice (1 or 2): ";

        if (!readInt(mode)) {
            if (cin.eof()) {
                return 0;
            }
            cout << "Invalid input. Please enter 1 or 2.\n";
            continue;
        }

        if (mode == 1) {
            StackUsingTwoQueues stack;
            runStackMenu(stack, "Stack Using Two Queues");
            break;
        } else if (mode == 2) {
            StackUsingOneQueue stack;
            runStackMenu(stack, "Stack Using One Queue");
            break;
        } else {
            cout << "Please select 1 or 2.\n";
        }
    }

    return 0;
}
