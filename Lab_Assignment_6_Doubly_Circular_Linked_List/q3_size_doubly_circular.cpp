#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    explicit DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

struct CNode {
    int data;
    CNode* next;
    explicit CNode(int val) : data(val), next(nullptr) {}
};

int sizeOfDoubly(const DNode* head) {
    int count = 0;
    for (const DNode* curr = head; curr != nullptr; curr = curr->next) {
        ++count;
    }
    return count;
}

int sizeOfCircular(const CNode* head) {
    if (head == nullptr) {
        return 0;
    }
    int count = 0;
    const CNode* curr = head;
    do {
        ++count;
        curr = curr->next;
    } while (curr != head);
    return count;
}

void freeDoubly(DNode*& head) {
    while (head != nullptr) {
        DNode* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

void freeCircular(CNode*& head, CNode*& tail) {
    if (head == nullptr) {
        return;
    }
    tail->next = nullptr;
    CNode* curr = head;
    while (curr != nullptr) {
        CNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = tail = nullptr;
}

int main() {
    string dllLine;
    string cllLine;

    cout << "Enter Doubly Linked List elements (space-separated): ";
    if (!getline(cin, dllLine)) {
        return 0;
    }
    cout << "Enter Circular Linked List elements (space-separated): ";
    if (!getline(cin, cllLine)) {
        return 0;
    }

    DNode* dHead = nullptr;
    DNode* dTail = nullptr;
    {
        istringstream iss(dllLine);
        int val = 0;
        while (iss >> val) {
            DNode* node = new DNode(val);
            if (dHead == nullptr) {
                dHead = dTail = node;
            } else {
                dTail->next = node;
                node->prev = dTail;
                dTail = node;
            }
        }
        if (!iss.eof()) {
            cout << "Error: Invalid integer in Doubly Linked List input.\n";
            freeDoubly(dHead);
            return 1;
        }
    }

    CNode* cHead = nullptr;
    CNode* cTail = nullptr;
    {
        istringstream iss(cllLine);
        int val = 0;
        while (iss >> val) {
            CNode* node = new CNode(val);
            if (cHead == nullptr) {
                cHead = cTail = node;
                node->next = cHead;
            } else {
                cTail->next = node;
                cTail = node;
                cTail->next = cHead;
            }
        }
        if (!iss.eof()) {
            cout << "Error: Invalid integer in Circular Linked List input.\n";
            freeDoubly(dHead);
            freeCircular(cHead, cTail);
            return 1;
        }
    }

    cout << "Size of Doubly Linked List: " << sizeOfDoubly(dHead) << "\n";
    cout << "Size of Circular Linked List: " << sizeOfCircular(cHead) << "\n";

    freeDoubly(dHead);
    freeCircular(cHead, cTail);
    return 0;
}
