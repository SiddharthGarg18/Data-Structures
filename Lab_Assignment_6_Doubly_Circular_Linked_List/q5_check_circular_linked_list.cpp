#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

/**
 * Checks whether a singly linked list is circular (last node connects back to head).
 * Uses slow/fast pointers to safely handle any non-head cycles without looping forever.
 */
bool isCircularLinkedList(const Node* head) {
    if (head == nullptr) {
        return false;
    }

    const Node* slow = head;
    const Node* fast = head;
    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            const Node* curr = slow;
            do {
                if (curr == head) {
                    return true;
                }
                curr = curr->next;
            } while (curr != slow);
            return false;
        }
    }
    return false;
}

int main() {
    string line;
    cout << "Enter node values (space-separated, e.g., 2 4 6 7 5): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    Node* head = nullptr;
    Node* tail = nullptr;
    int value = 0;

    while (iss >> value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        while (head != nullptr) {
            Node* nextNode = head->next;
            delete head;
            head = nextNode;
        }
        return 1;
    }

    int makeCircular = 0;
    cout << "Make last node link back to head? (1 for Yes, 0 for No): ";
    if (!(cin >> makeCircular) || (makeCircular != 0 && makeCircular != 1)) {
        cout << "Error: Enter 1 or 0.\n";
        while (head != nullptr) {
            Node* nextNode = head->next;
            delete head;
            head = nextNode;
        }
        return 1;
    }

    if (makeCircular == 1 && tail != nullptr) {
        tail->next = head;
    }

    cout << (isCircularLinkedList(head) ? "True" : "False") << "\n";

    if (tail != nullptr) {
        tail->next = nullptr;
    }
    while (head != nullptr) {
        Node* nextNode = head->next;
        delete head;
        head = nextNode;
    }
    return 0;
}
