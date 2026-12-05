#include <iostream>
#include <limits>
#include <string>

using namespace std;

class ListInterface {
public:
    virtual ~ListInterface() = default;
    virtual void insertFirst(int value) = 0;
    virtual void insertLast(int value) = 0;
    virtual bool insertAfter(int target, int value) = 0;
    virtual bool insertBefore(int target, int value) = 0;
    virtual bool deleteNode(int target) = 0;
    virtual int search(int target) const = 0;
    virtual void display() const = 0;
};

/**
 * Doubly Linked List implementation supporting full insertion, deletion, and search.
 */
class DoublyLinkedList : public ListInterface {
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() override {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    void insertFirst(int value) override {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        cout << value << " inserted at beginning.\n";
    }

    void insertLast(int value) override {
        Node* newNode = new Node(value);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        cout << value << " inserted at end.\n";
    }

    bool insertAfter(int target, int value) override {
        Node* curr = findNode(target);
        if (curr == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        if (curr == tail) {
            insertLast(value);
            return true;
        }
        Node* newNode = new Node(value);
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;
        cout << value << " inserted after " << target << ".\n";
        return true;
    }

    bool insertBefore(int target, int value) override {
        Node* curr = findNode(target);
        if (curr == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        if (curr == head) {
            insertFirst(value);
            return true;
        }
        Node* newNode = new Node(value);
        newNode->prev = curr->prev;
        newNode->next = curr;
        curr->prev->next = newNode;
        curr->prev = newNode;
        cout << value << " inserted before " << target << ".\n";
        return true;
    }

    bool deleteNode(int target) override {
        Node* curr = findNode(target);
        if (curr == nullptr) {
            cout << "Node " << target << " not found.\n";
            return false;
        }

        if (curr == head && curr == tail) {
            head = tail = nullptr;
        } else if (curr == head) {
            head = head->next;
            head->prev = nullptr;
        } else if (curr == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        } else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
        }

        delete curr;
        cout << "Deleted node " << target << ".\n";
        return true;
    }

    int search(int target) const override {
        int pos = 1;
        for (Node* curr = head; curr != nullptr; curr = curr->next, ++pos) {
            if (curr->data == target) {
                return pos;
            }
        }
        return -1;
    }

    void display() const override {
        if (head == nullptr) {
            cout << "Doubly Linked List is empty.\n";
            return;
        }
        cout << "Doubly Linked List: NULL <- ";
        for (Node* curr = head; curr != nullptr; curr = curr->next) {
            cout << curr->data;
            if (curr->next != nullptr) {
                cout << " <-> ";
            }
        }
        cout << " -> NULL\n";
    }

private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        explicit Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;

    Node* findNode(int target) const {
        for (Node* curr = head; curr != nullptr; curr = curr->next) {
            if (curr->data == target) {
                return curr;
            }
        }
        return nullptr;
    }
};

/**
 * Circular Singly Linked List implementation maintaining tail->next == head.
 */
class CircularLinkedList : public ListInterface {
public:
    CircularLinkedList() : head(nullptr), tail(nullptr) {}

    ~CircularLinkedList() override {
        if (head == nullptr) {
            return;
        }
        tail->next = nullptr;
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    void insertFirst(int value) override {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
            newNode->next = head;
        } else {
            newNode->next = head;
            head = newNode;
            tail->next = head;
        }
        cout << value << " inserted at beginning.\n";
    }

    void insertLast(int value) override {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
            newNode->next = head;
        } else {
            tail->next = newNode;
            tail = newNode;
            tail->next = head;
        }
        cout << value << " inserted at end.\n";
    }

    bool insertAfter(int target, int value) override {
        Node* curr = findNode(target);
        if (curr == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        if (curr == tail) {
            insertLast(value);
            return true;
        }
        Node* newNode = new Node(value);
        newNode->next = curr->next;
        curr->next = newNode;
        cout << value << " inserted after " << target << ".\n";
        return true;
    }

    bool insertBefore(int target, int value) override {
        if (head == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        if (head->data == target) {
            insertFirst(value);
            return true;
        }

        Node* prev = head;
        Node* curr = head->next;
        while (curr != head && curr->data != target) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == head) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }

        Node* newNode = new Node(value);
        newNode->next = curr;
        prev->next = newNode;
        cout << value << " inserted before " << target << ".\n";
        return true;
    }

    bool deleteNode(int target) override {
        if (head == nullptr) {
            cout << "Node " << target << " not found.\n";
            return false;
        }

        Node* prev = tail;
        Node* curr = head;
        bool found = false;
        do {
            if (curr->data == target) {
                found = true;
                break;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);

        if (!found) {
            cout << "Node " << target << " not found.\n";
            return false;
        }

        if (curr == head && curr == tail) {
            head = tail = nullptr;
        } else if (curr == head) {
            head = head->next;
            tail->next = head;
        } else if (curr == tail) {
            tail = prev;
            tail->next = head;
        } else {
            prev->next = curr->next;
        }

        delete curr;
        cout << "Deleted node " << target << ".\n";
        return true;
    }

    int search(int target) const override {
        if (head == nullptr) {
            return -1;
        }
        int pos = 1;
        Node* curr = head;
        do {
            if (curr->data == target) {
                return pos;
            }
            curr = curr->next;
            ++pos;
        } while (curr != head);
        return -1;
    }

    void display() const override {
        if (head == nullptr) {
            cout << "Circular Linked List is empty.\n";
            return;
        }
        cout << "Circular Linked List: ";
        Node* curr = head;
        do {
            cout << curr->data << " -> ";
            curr = curr->next;
        } while (curr != head);
        cout << "(head: " << head->data << ")\n";
    }

private:
    struct Node {
        int data;
        Node* next;
        explicit Node(int val) : data(val), next(nullptr) {}
    };

    Node* head;
    Node* tail;

    Node* findNode(int target) const {
        if (head == nullptr) {
            return nullptr;
        }
        Node* curr = head;
        do {
            if (curr->data == target) {
                return curr;
            }
            curr = curr->next;
        } while (curr != head);
        return nullptr;
    }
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

void runListMenu(ListInterface& list, const string& title) {
    int choice = -1;
    while (true) {
        cout << "\n--- " << title << " Menu ---\n"
             << "1. Insert as first node\n"
             << "2. Insert as last node\n"
             << "3. Insert after a specific node\n"
             << "4. Insert before a specific node\n"
             << "5. Delete a specific node\n"
             << "6. Search for a node\n"
             << "7. Display list\n"
             << "0. Exit\n"
             << "Enter your choice: ";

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

        int value = 0;
        int target = 0;
        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                if (readInt(value)) {
                    list.insertFirst(value);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                cout << "Enter value to insert: ";
                if (readInt(value)) {
                    list.insertLast(value);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 3:
                cout << "Enter target node value and new value: ";
                if (readInt(target) && readInt(value)) {
                    list.insertAfter(target, value);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 4:
                cout << "Enter target node value and new value: ";
                if (readInt(target) && readInt(value)) {
                    list.insertBefore(target, value);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 5:
                cout << "Enter node value to delete: ";
                if (readInt(target)) {
                    list.deleteNode(target);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 6:
                cout << "Enter node value to search: ";
                if (readInt(target)) {
                    int pos = list.search(target);
                    if (pos != -1) {
                        cout << "Node " << target << " found at position " << pos << ".\n";
                    } else {
                        cout << "Node " << target << " not found.\n";
                    }
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 7:
                list.display();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 7.\n";
                break;
        }
    }
}

int main() {
    int mode = 0;
    while (true) {
        cout << "Choose Linked List type:\n"
             << "1. Doubly Linked List\n"
             << "2. Circular Linked List\n"
             << "Enter choice (1 or 2): ";
        if (!readInt(mode)) {
            if (cin.eof()) {
                return 0;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (mode == 1) {
            DoublyLinkedList dll;
            runListMenu(dll, "Doubly Linked List");
            break;
        } else if (mode == 2) {
            CircularLinkedList cll;
            runListMenu(cll, "Circular Linked List");
            break;
        } else {
            cout << "Please enter 1 or 2.\n";
        }
    }
    return 0;
}
