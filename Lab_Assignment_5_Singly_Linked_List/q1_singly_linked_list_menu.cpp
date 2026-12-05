#include <iostream>
#include <limits>

using namespace std;

class SinglyLinkedList {
public:
    SinglyLinkedList() : head(nullptr) {}

    ~SinglyLinkedList() {
        while (head != nullptr) {
            Node* nextNode = head->next;
            delete head;
            head = nextNode;
        }
    }

    void insertAtBeginning(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        cout << value << " inserted at beginning.\n";
    }

    void insertAtEnd(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = newNode;
        }
        cout << value << " inserted at end.\n";
    }

    bool insertAfter(int target, int value) {
        Node* curr = head;
        while (curr != nullptr && curr->data != target) {
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        Node* newNode = new Node(value);
        newNode->next = curr->next;
        curr->next = newNode;
        cout << value << " inserted after " << target << ".\n";
        return true;
    }

    bool insertBefore(int target, int value) {
        if (head == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        if (head->data == target) {
            insertAtBeginning(value);
            return true;
        }
        Node* prev = head;
        while (prev->next != nullptr && prev->next->data != target) {
            prev = prev->next;
        }
        if (prev->next == nullptr) {
            cout << "Target node " << target << " not found.\n";
            return false;
        }
        Node* newNode = new Node(value);
        newNode->next = prev->next;
        prev->next = newNode;
        cout << value << " inserted before " << target << ".\n";
        return true;
    }

    bool deleteFromBeginning() {
        if (head == nullptr) {
            cout << "List is empty! Cannot delete.\n";
            return false;
        }
        Node* removed = head;
        int val = removed->data;
        head = head->next;
        delete removed;
        cout << "Deleted " << val << " from beginning.\n";
        return true;
    }

    bool deleteFromEnd() {
        if (head == nullptr) {
            cout << "List is empty! Cannot delete.\n";
            return false;
        }
        if (head->next == nullptr) {
            int val = head->data;
            delete head;
            head = nullptr;
            cout << "Deleted " << val << " from end.\n";
            return true;
        }
        Node* prev = head;
        while (prev->next->next != nullptr) {
            prev = prev->next;
        }
        int val = prev->next->data;
        delete prev->next;
        prev->next = nullptr;
        cout << "Deleted " << val << " from end.\n";
        return true;
    }

    bool deleteSpecific(int target) {
        if (head == nullptr) {
            cout << "Node " << target << " not found.\n";
            return false;
        }
        if (head->data == target) {
            Node* removed = head;
            head = head->next;
            delete removed;
            cout << "Deleted node " << target << ".\n";
            return true;
        }
        Node* prev = head;
        while (prev->next != nullptr && prev->next->data != target) {
            prev = prev->next;
        }
        if (prev->next == nullptr) {
            cout << "Node " << target << " not found.\n";
            return false;
        }
        Node* removed = prev->next;
        prev->next = removed->next;
        delete removed;
        cout << "Deleted node " << target << ".\n";
        return true;
    }

    int search(int target) const {
        int pos = 1;
        for (Node* curr = head; curr != nullptr; curr = curr->next, ++pos) {
            if (curr->data == target) {
                return pos;
            }
        }
        return -1;
    }

    void display() const {
        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }
        cout << "Singly Linked List: ";
        for (Node* curr = head; curr != nullptr; curr = curr->next) {
            cout << curr->data << "->";
        }
        cout << "NULL\n";
    }

private:
    struct Node {
        int data;
        Node* next;
        explicit Node(int val) : data(val), next(nullptr) {}
    };

    Node* head;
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
    SinglyLinkedList list;
    int choice = -1;

    while (true) {
        cout << "\n--- Singly Linked List Menu ---\n"
             << "1. Insert at beginning\n"
             << "2. Insert at end\n"
             << "3. Insert after a specific node\n"
             << "4. Insert before a specific node\n"
             << "5. Delete from beginning\n"
             << "6. Delete from end\n"
             << "7. Delete a specific node\n"
             << "8. Search for a node\n"
             << "9. Display list\n"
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

        int val = 0;
        int target = 0;
        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                if (readInt(val)) {
                    list.insertAtBeginning(val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                cout << "Enter value to insert: ";
                if (readInt(val)) {
                    list.insertAtEnd(val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 3:
                cout << "Enter target node value and new value: ";
                if (readInt(target) && readInt(val)) {
                    list.insertAfter(target, val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 4:
                cout << "Enter target node value and new value: ";
                if (readInt(target) && readInt(val)) {
                    list.insertBefore(target, val);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 5:
                list.deleteFromBeginning();
                break;
            case 6:
                list.deleteFromEnd();
                break;
            case 7:
                cout << "Enter node value to delete: ";
                if (readInt(target)) {
                    list.deleteSpecific(target);
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 8:
                cout << "Enter node value to search: ";
                if (readInt(target)) {
                    int pos = list.search(target);
                    if (pos != -1) {
                        cout << "Node " << target << " found at position " << pos << " from head.\n";
                    } else {
                        cout << "Node " << target << " not found.\n";
                    }
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 9:
                list.display();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 9.\n";
                break;
        }
    }

    return 0;
}
