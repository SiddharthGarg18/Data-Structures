#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

class BinarySearchTree {
public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        freeTree(root);
    }

    bool insert(int key) {
        bool inserted = false;
        root = insertRec(root, key, inserted);
        return inserted;
    }

    bool remove(int key) {
        bool deleted = false;
        root = removeRec(root, key, deleted);
        return deleted;
    }

    int maxDepth() const {
        return maxDepthRec(root);
    }

    int minDepth() const {
        return minDepthRec(root);
    }

    void printInorder() const {
        if (root == nullptr) {
            cout << "BST is empty.\n";
            return;
        }
        cout << "In-order traversal: ";
        inorderRec(root);
        cout << "\n";
    }

private:
    struct Node {
        int data;
        Node* left;
        Node* right;
        explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
    };

    Node* root;

    Node* insertRec(Node* node, int key, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(key);
        }
        if (key < node->data) {
            node->left = insertRec(node->left, key, inserted);
        } else if (key > node->data) {
            node->right = insertRec(node->right, key, inserted);
        }
        return node;
    }

    Node* findMin(Node* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* removeRec(Node* node, int key, bool& deleted) {
        if (node == nullptr) {
            return nullptr;
        }
        if (key < node->data) {
            node->left = removeRec(node->left, key, deleted);
        } else if (key > node->data) {
            node->right = removeRec(node->right, key, deleted);
        } else {
            deleted = true;
            if (node->left == nullptr) {
                Node* rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (node->right == nullptr) {
                Node* leftChild = node->left;
                delete node;
                return leftChild;
            }
            Node* successor = findMin(node->right);
            node->data = successor->data;
            bool dummy = false;
            node->right = removeRec(node->right, successor->data, dummy);
        }
        return node;
    }

    int maxDepthRec(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return 1 + max(maxDepthRec(node->left), maxDepthRec(node->right));
    }

    int minDepthRec(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        if (node->left == nullptr && node->right == nullptr) {
            return 1;
        }
        if (node->left == nullptr) {
            return 1 + minDepthRec(node->right);
        }
        if (node->right == nullptr) {
            return 1 + minDepthRec(node->left);
        }
        return 1 + min(minDepthRec(node->left), minDepthRec(node->right));
    }

    void inorderRec(const Node* node) const {
        if (node == nullptr) {
            return;
        }
        inorderRec(node->left);
        cout << node->data << " ";
        inorderRec(node->right);
    }

    void freeTree(Node* node) {
        if (node == nullptr) {
            return;
        }
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }
};

bool readInt(int& value) {
    if (cin >> value) {
        return true;
    }
    if (cin.eof()) {
        return false;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

int main() {
    BinarySearchTree bst;
    int choice = -1;

    while (true) {
        cout << "\n--- BST Insert / Delete / Depth Menu ---\n"
             << "1. Insert element (no duplicates)\n"
             << "2. Delete element\n"
             << "3. Maximum depth\n"
             << "4. Minimum depth\n"
             << "5. Display In-order\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!readInt(choice)) {
            if (cin.eof()) {
                break;
            }
            cout << "Invalid input.\n";
            continue;
        }
        if (choice == 0) {
            cout << "Exiting.\n";
            break;
        }

        int key = 0;
        switch (choice) {
            case 1:
                cout << "Enter integer to insert: ";
                if (readInt(key)) {
                    cout << (bst.insert(key) ? "Inserted.\n" : "Duplicate not allowed; ignored.\n");
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                cout << "Enter integer to delete: ";
                if (readInt(key)) {
                    cout << (bst.remove(key) ? "Deleted.\n" : "Element not found.\n");
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 3:
                cout << "Maximum depth of BST: " << bst.maxDepth() << "\n";
                break;
            case 4:
                cout << "Minimum depth of BST: " << bst.minDepth() << "\n";
                break;
            case 5:
                bst.printInorder();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 5.\n";
                break;
        }
    }

    return 0;
}
