#include <cctype>
#include <iostream>
#include <string>

using namespace std;

struct Node {
    char data;
    Node* prev;
    Node* next;
    explicit Node(char ch) : data(ch), prev(nullptr), next(nullptr) {}
};

void appendNode(Node*& head, Node*& tail, char ch) {
    Node* newNode = new Node(ch);
    if (head == nullptr) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

bool isPalindrome(const Node* head, const Node* tail) {
    if (head == nullptr) {
        return true;
    }
    const Node* left = head;
    const Node* right = tail;
    while (left != right && left->prev != right) {
        if (left->data != right->data) {
            return false;
        }
        left = left->next;
        right = right->prev;
    }
    return true;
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
    cout << "Enter characters for doubly linked list (e.g., LEVEL or L E V E L): ";
    if (!getline(cin, line)) {
        return 0;
    }

    Node* head = nullptr;
    Node* tail = nullptr;
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            appendNode(head, tail, ch);
        }
    }

    cout << (isPalindrome(head, tail) ? "True" : "False") << "\n";
    freeList(head);
    return 0;
}
