#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

void appendCircular(Node*& head, Node*& tail, int value) {
    Node* newNode = new Node(value);
    if (head == nullptr) {
        head = tail = newNode;
        newNode->next = head;
    } else {
        tail->next = newNode;
        tail = newNode;
        tail->next = head;
    }
}

void displayRepeatingHead(const Node* head) {
    if (head == nullptr) {
        cout << "Circular Linked List is empty.\n";
        return;
    }
    const Node* curr = head;
    do {
        cout << curr->data << " ";
        curr = curr->next;
    } while (curr != head);
    cout << head->data << "\n";
}

void freeCircular(Node*& head, Node*& tail) {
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
    head = tail = nullptr;
}

int main() {
    string line;
    cout << "Enter circular linked list node values (space-separated, e.g., 20 100 40 80 60): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    Node* head = nullptr;
    Node* tail = nullptr;
    int value = 0;

    while (iss >> value) {
        appendCircular(head, tail, value);
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        freeCircular(head, tail);
        return 1;
    }

    cout << "Output: ";
    displayRepeatingHead(head);
    freeCircular(head, tail);
    return 0;
}
