#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

Node* reverseList(Node* head) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr != nullptr) {
        Node* nextNode = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }
    return prev;
}

void printList(const Node* head) {
    for (const Node* curr = head; curr != nullptr; curr = curr->next) {
        cout << curr->data << "->";
    }
    cout << "NULL\n";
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
    cout << "Enter linked list values (space-separated, e.g., 1 2 3 4): ";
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

    head = reverseList(head);
    cout << "Reversed list: ";
    printList(head);

    freeList(head);
    return 0;
}
