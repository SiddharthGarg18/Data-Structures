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

void preorder(const Node* node) {
    if (node == nullptr) {
        return;
    }
    cout << node->data << " ";
    preorder(node->left);
    preorder(node->right);
}

void inorder(const Node* node) {
    if (node == nullptr) {
        return;
    }
    inorder(node->left);
    cout << node->data << " ";
    inorder(node->right);
}

void postorder(const Node* node) {
    if (node == nullptr) {
        return;
    }
    postorder(node->left);
    postorder(node->right);
    cout << node->data << " ";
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
    cout << "Enter level-order tree nodes (use -1 or null for empty, e.g., 1 2 3 -1 -1 4 5): ";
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

    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return 0;
    }

    cout << "Pre-order: ";
    preorder(root);
    cout << "\nIn-order: ";
    inorder(root);
    cout << "\nPost-order: ";
    postorder(root);
    cout << "\n";

    freeTree(root);
    return 0;
}
