#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

bool isNullToken(const string& token) {
    return token == "-1" || token == "null" || token == "NULL" || token == "N";
}

bool parseIntToken(const string& token, int& value) {
    size_t idx = 0;
    try {
        value = stoi(token, &idx);
    } catch (...) {
        return false;
    }
    return idx == token.size();
}

Node* buildTreeFromLevelOrder(const vector<string>& tokens, bool& valid) {
    valid = true;
    if (tokens.empty() || isNullToken(tokens[0])) {
        return nullptr;
    }

    int rootVal = 0;
    if (!parseIntToken(tokens[0], rootVal)) {
        valid = false;
        return nullptr;
    }

    Node* root = new Node(rootVal);
    queue<Node*> q;
    q.push(root);

    size_t i = 1;
    while (!q.empty() && i < tokens.size()) {
        Node* curr = q.front();
        q.pop();

        if (i < tokens.size() && !isNullToken(tokens[i])) {
            int val = 0;
            if (!parseIntToken(tokens[i], val)) {
                valid = false;
                return root;
            }
            curr->left = new Node(val);
            q.push(curr->left);
        }
        ++i;

        if (i < tokens.size() && !isNullToken(tokens[i])) {
            int val = 0;
            if (!parseIntToken(tokens[i], val)) {
                valid = false;
                return root;
            }
            curr->right = new Node(val);
            q.push(curr->right);
        }
        ++i;
    }
    return root;
}

bool hasDuplicateHelper(const Node* node, unordered_set<int>& seen) {
    if (node == nullptr) {
        return false;
    }
    if (!seen.insert(node->data).second) {
        return true;
    }
    return hasDuplicateHelper(node->left, seen) ||
           hasDuplicateHelper(node->right, seen);
}

bool hasTreeDuplicates(const Node* root) {
    unordered_set<int> seen;
    return hasDuplicateHelper(root, seen);
}

void freeTree(Node* node) {
    if (node == nullptr) {
        return;
    }
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

int main() {
    string line;
    cout << "Enter level-order binary tree nodes (use -1 or null for empty, e.g., 1 2 3 2): ";
    if (!getline(cin, line)) {
        return 0;
    }

    istringstream iss(line);
    vector<string> tokens;
    string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }

    bool valid = true;
    Node* root = buildTreeFromLevelOrder(tokens, valid);
    if (!valid) {
        cout << "Error: Invalid node value in input.\n";
        freeTree(root);
        return 1;
    }

    cout << (hasTreeDuplicates(root) ? "Duplicates Found" : "No Duplicates") << "\n";
    freeTree(root);
    return 0;
}
