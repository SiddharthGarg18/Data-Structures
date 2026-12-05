#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using namespace std;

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

bool readMatrix(int rows, int cols, vector<vector<int>>& mat) {
    mat.assign(rows, vector<int>(cols, 0));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!readInt(mat[i][j])) {
                return false;
            }
        }
    }
    return true;
}

void printMatrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        for (size_t j = 0; j < row.size(); ++j) {
            cout << row[j];
            if (j + 1 < row.size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }
}

void handleReverseArray() {
    int n = 0;
    cout << "Enter number of elements: ";
    if (!readInt(n) || n < 0) {
        cout << "Invalid array size.\n";
        return;
    }
    vector<int> arr(n);
    if (n > 0) {
        cout << "Enter " << n << " integers: ";
        for (int i = 0; i < n; ++i) {
            if (!readInt(arr[i])) {
                cout << "Invalid integer.\n";
                return;
            }
        }
    }
    int left = 0;
    int right = n - 1;
    while (left < right) {
        swap(arr[left++], arr[right--]);
    }
    cout << "Reversed array: ";
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << (i + 1 < n ? " " : "");
    }
    cout << "\n";
}

void handleMatrixMultiplication() {
    int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
    cout << "Enter rows and columns of Matrix A: ";
    if (!readInt(r1) || !readInt(c1) || r1 <= 0 || c1 <= 0) {
        cout << "Invalid dimensions.\n";
        return;
    }
    cout << "Enter rows and columns of Matrix B: ";
    if (!readInt(r2) || !readInt(c2) || r2 <= 0 || c2 <= 0) {
        cout << "Invalid dimensions.\n";
        return;
    }
    if (c1 != r2) {
        cout << "Matrix multiplication not possible (columns of A must equal rows of B).\n";
        return;
    }

    vector<vector<int>> a;
    vector<vector<int>> b;
    cout << "Enter elements of Matrix A (" << r1 << "x" << c1 << "):\n";
    if (!readMatrix(r1, c1, a)) {
        cout << "Invalid matrix input.\n";
        return;
    }
    cout << "Enter elements of Matrix B (" << r2 << "x" << c2 << "):\n";
    if (!readMatrix(r2, c2, b)) {
        cout << "Invalid matrix input.\n";
        return;
    }

    vector<vector<int>> product(r1, vector<int>(c2, 0));
    for (int i = 0; i < r1; ++i) {
        for (int k = 0; k < c1; ++k) {
            for (int j = 0; j < c2; ++j) {
                product[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    cout << "Product Matrix (" << r1 << "x" << c2 << "):\n";
    printMatrix(product);
}

void handleMatrixTranspose() {
    int r = 0, c = 0;
    cout << "Enter rows and columns of Matrix: ";
    if (!readInt(r) || !readInt(c) || r <= 0 || c <= 0) {
        cout << "Invalid dimensions.\n";
        return;
    }
    vector<vector<int>> mat;
    cout << "Enter elements of Matrix (" << r << "x" << c << "):\n";
    if (!readMatrix(r, c, mat)) {
        cout << "Invalid matrix input.\n";
        return;
    }

    vector<vector<int>> trans(c, vector<int>(r, 0));
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            trans[j][i] = mat[i][j];
        }
    }

    cout << "Transpose Matrix (" << c << "x" << r << "):\n";
    printMatrix(trans);
}

int main() {
    int choice = -1;
    while (true) {
        cout << "\n--- Array & Matrix Operations ---\n"
             << "1. Reverse Array\n"
             << "2. Matrix Multiplication\n"
             << "3. Transpose of a Matrix\n"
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
        switch (choice) {
            case 1:
                handleReverseArray();
                break;
            case 2:
                handleMatrixMultiplication();
                break;
            case 3:
                handleMatrixTranspose();
                break;
            default:
                cout << "Invalid choice. Select between 0 and 3.\n";
                break;
        }
    }
    return 0;
}
