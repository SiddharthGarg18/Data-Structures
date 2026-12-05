#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

const Node* findMiddle(const Node* head) {
    const Node* slow = head;
    const Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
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
    cout << "Enter linked list values (space-separated, e.g., 1 2 3 4 5): ";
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
        cout << "Error: Invalid integer in input.\n";
        freeList(head);
        return 1;
    }

    const Node* mid = findMiddle(head);
    if (mid == nullptr) {
        cout << "Linked list is empty.\n";
    } else {
        cout << "Middle element: " << mid->data << "\n";
    }

    freeList(head);
    return 0;
}
