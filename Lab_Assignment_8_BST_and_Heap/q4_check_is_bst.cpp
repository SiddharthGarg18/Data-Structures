#include <iostream>
#include <queue>
#include <sstream>
#include <string>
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

/**
 * Validates strict BST ordering using ancestor node pointers as bounds.
 */
bool isBstHelper(const Node* node, const Node* minNode, const Node* maxNode) {
    if (node == nullptr) {
        return true;
    }
    if (minNode != nullptr && node->data <= minNode->data) {
        return false;
    }
    if (maxNode != nullptr && node->data >= maxNode->data) {
        return false;
    }
    return isBstHelper(node->left, minNode, node) &&
           isBstHelper(node->right, node, maxNode);
}

bool isBST(const Node* root) {
    return isBstHelper(root, nullptr, nullptr);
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
    cout << "Enter level-order tree nodes (use -1 or null for empty, e.g., 5 3 7 2 4 6 8): ";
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

    cout << (isBST(root) ? "BST" : "Not a BST") << "\n";
    freeTree(root);
    return 0;
}
