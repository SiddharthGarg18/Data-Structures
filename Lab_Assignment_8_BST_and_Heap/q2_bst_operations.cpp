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

    bool searchRecursive(int key) const {
        return searchRec(root, key) != nullptr;
    }

    bool searchIterative(int key) const {
        const Node* curr = root;
        while (curr != nullptr) {
            if (key == curr->data) {
                return true;
            }
            curr = (key < curr->data) ? curr->left : curr->right;
        }
        return false;
    }

    bool findMax(int& maxVal) const {
        const Node* maxNode = maxNodeOf(root);
        if (maxNode == nullptr) {
            return false;
        }
        maxVal = maxNode->data;
        return true;
    }

    bool findMin(int& minVal) const {
        const Node* minNode = minNodeOf(root);
        if (minNode == nullptr) {
            return false;
        }
        minVal = minNode->data;
        return true;
    }

    /**
     * Finds the in-order successor of `key`.
     * Sets `foundKey` false if `key` is not in the BST.
     */
    bool inorderSuccessor(int key, int& successorVal, bool& foundKey) const {
        const Node* target = searchRec(root, key);
        if (target == nullptr) {
            foundKey = false;
            return false;
        }
        foundKey = true;

        if (target->right != nullptr) {
            successorVal = minNodeOf(target->right)->data;
            return true;
        }

        const Node* successor = nullptr;
        const Node* curr = root;
        while (curr != nullptr) {
            if (key < curr->data) {
                successor = curr;
                curr = curr->left;
            } else if (key > curr->data) {
                curr = curr->right;
            } else {
                break;
            }
        }

        if (successor == nullptr) {
            return false;
        }
        successorVal = successor->data;
        return true;
    }

    /**
     * Finds the in-order predecessor of `key`.
     * Sets `foundKey` false if `key` is not in the BST.
     */
    bool inorderPredecessor(int key, int& predecessorVal, bool& foundKey) const {
        const Node* target = searchRec(root, key);
        if (target == nullptr) {
            foundKey = false;
            return false;
        }
        foundKey = true;

        if (target->left != nullptr) {
            predecessorVal = maxNodeOf(target->left)->data;
            return true;
        }

        const Node* predecessor = nullptr;
        const Node* curr = root;
        while (curr != nullptr) {
            if (key > curr->data) {
                predecessor = curr;
                curr = curr->right;
            } else if (key < curr->data) {
                curr = curr->left;
            } else {
                break;
            }
        }

        if (predecessor == nullptr) {
            return false;
        }
        predecessorVal = predecessor->data;
        return true;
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

    const Node* searchRec(const Node* node, int key) const {
        if (node == nullptr || node->data == key) {
            return node;
        }
        return (key < node->data) ? searchRec(node->left, key)
                                  : searchRec(node->right, key);
    }

    const Node* minNodeOf(const Node* node) const {
        if (node == nullptr) {
            return nullptr;
        }
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    const Node* maxNodeOf(const Node* node) const {
        if (node == nullptr) {
            return nullptr;
        }
        while (node->right != nullptr) {
            node = node->right;
        }
        return node;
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
        cout << "\n--- BST Operations Menu ---\n"
             << "1. Insert element\n"
             << "2. Search (Recursive)\n"
             << "3. Search (Non-Recursive)\n"
             << "4. Maximum element\n"
             << "5. Minimum element\n"
             << "6. In-order Successor\n"
             << "7. In-order Predecessor\n"
             << "8. Display In-order\n"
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
        int result = 0;
        bool foundKey = false;
        switch (choice) {
            case 1:
                cout << "Enter integer to insert: ";
                if (readInt(key)) {
                    cout << (bst.insert(key) ? "Inserted.\n" : "Duplicate ignored.\n");
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 2:
                cout << "Enter key to search (recursive): ";
                if (readInt(key)) {
                    cout << (bst.searchRecursive(key) ? "Found.\n" : "Not found.\n");
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 3:
                cout << "Enter key to search (iterative): ";
                if (readInt(key)) {
                    cout << (bst.searchIterative(key) ? "Found.\n" : "Not found.\n");
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 4:
                if (bst.findMax(result)) {
                    cout << "Maximum element: " << result << "\n";
                } else {
                    cout << "BST is empty.\n";
                }
                break;
            case 5:
                if (bst.findMin(result)) {
                    cout << "Minimum element: " << result << "\n";
                } else {
                    cout << "BST is empty.\n";
                }
                break;
            case 6:
                cout << "Enter key to find in-order successor: ";
                if (readInt(key)) {
                    if (bst.inorderSuccessor(key, result, foundKey)) {
                        cout << "In-order successor of " << key << ": " << result << "\n";
                    } else if (!foundKey) {
                        cout << "Key " << key << " not found in BST.\n";
                    } else {
                        cout << "No in-order successor exists for " << key << ".\n";
                    }
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 7:
                cout << "Enter key to find in-order predecessor: ";
                if (readInt(key)) {
                    if (bst.inorderPredecessor(key, result, foundKey)) {
                        cout << "In-order predecessor of " << key << ": " << result << "\n";
                    } else if (!foundKey) {
                        cout << "Key " << key << " not found in BST.\n";
                    } else {
                        cout << "No in-order predecessor exists for " << key << ".\n";
                    }
                } else {
                    cout << "Invalid integer.\n";
                }
                break;
            case 8:
                bst.printInorder();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 8.\n";
                break;
        }
    }

    return 0;
}
