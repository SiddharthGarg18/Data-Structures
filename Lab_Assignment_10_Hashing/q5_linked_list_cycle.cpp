#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

struct Node {
    int data;
    Node* next;
    explicit Node(int val) : data(val), next(nullptr) {}
};

bool hasCycle(const Node* head) {
    unordered_set<const Node*> visited;
    for (const Node* curr = head; curr != nullptr; curr = curr->next) {
        if (!visited.insert(curr).second) {
            return true;
        }
    }
    return false;
}

int main() {
    string line;
    cout << "Enter linked list node values (space-separated, e.g., 1 2 3 4): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    vector<Node*> nodes;
    int val = 0;
    while (iss >> val) {
        Node* node = new Node(val);
        if (!nodes.empty()) {
            nodes.back()->next = node;
        }
        nodes.push_back(node);
    }

    if (!iss.eof()) {
        cout << "Error: Invalid integer in input.\n";
        for (Node* n : nodes) {
            delete n;
        }
        return 1;
    }

    int loopPos = 0;
    cout << "Enter 1-based node position where tail links back (0 for no loop): ";
    if (!(cin >> loopPos) || loopPos < 0 || loopPos > static_cast<int>(nodes.size())) {
        cout << "Error: Invalid loop position.\n";
        for (Node* n : nodes) {
            delete n;
        }
        return 1;
    }

    if (!nodes.empty() && loopPos > 0) {
        nodes.back()->next = nodes[loopPos - 1];
    }

    Node* head = nodes.empty() ? nullptr : nodes[0];
    cout << (hasCycle(head) ? "true" : "false") << "\n";

    if (!nodes.empty()) {
        nodes.back()->next = nullptr;
    }
    for (Node* n : nodes) {
        delete n;
    }
    return 0;
}
