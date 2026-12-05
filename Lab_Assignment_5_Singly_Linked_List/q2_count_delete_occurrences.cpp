#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

int countAndDeleteOccurrences(Node*& head, int key) {
    Node dummy(0);
    dummy.next = head;
    Node* curr = &dummy;
    int count = 0;

    while (curr->next != nullptr) {
        if (curr->next->data == key) {
            Node* toDelete = curr->next;
            curr->next = toDelete->next;
            delete toDelete;
            ++count;
        } else {
            curr = curr->next;
        }
    }

    head = dummy.next;
    return count;
}

void freeList(Node*& head) {
    while (head != nullptr) {
        Node* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

int main() {
    string line;
    cout << "Enter linked list values (space-separated, e.g., 1 2 1 2 1 3 1): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    Node* head = nullptr;
    Node* tail = nullptr;
    int val = 0;
    while (iss >> val) {
        Node* node = new Node(val);
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    if (!iss.eof()) {
        cout << "Error: Invalid integer in list input.\n";
        freeList(head);
        return 1;
    }

    int key = 0;
    cout << "Enter key to count and delete: ";
    if (!(cin >> key)) {
        cout << "Error: Invalid key.\n";
        freeList(head);
        return 1;
    }

    int count = countAndDeleteOccurrences(head, key);
    cout << "Count: " << count << "\n";
    cout << "Updated Linked List: ";
    if (head == nullptr) {
        cout << "Empty\n";
    } else {
        for (Node* curr = head; curr != nullptr; curr = curr->next) {
            cout << curr->data << (curr->next != nullptr ? "->" : "");
        }
        cout << "\n";
    }

    freeList(head);
    return 0;
}
