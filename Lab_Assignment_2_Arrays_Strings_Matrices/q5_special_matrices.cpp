#include <iostream>
#include <limits>
#include <vector>

using namespace std;

enum MatrixType {
    DIAGONAL = 1,
    TRIDIAGONAL = 2,
    LOWER_TRIANGULAR = 3,
    UPPER_TRIANGULAR = 4,
    SYMMETRIC = 5
};

/**
 * Stores special square matrices (diagonal, tri-diagonal, lower/upper triangular,
 * and symmetric) using compact 1-D arrays instead of full n x n storage.
 */
class CompactMatrix {
public:
    CompactMatrix(int dimension, MatrixType matrixType)
        : n(dimension), type(matrixType), data(requiredSize(dimension, matrixType), 0) {}

    static int requiredSize(int n, MatrixType type) {
        switch (type) {
            case DIAGONAL:
                return n;
            case TRIDIAGONAL:
                return 3 * n - 2;
            case LOWER_TRIANGULAR:
            case UPPER_TRIANGULAR:
            case SYMMETRIC:
                return n * (n + 1) / 2;
        }
        return 0;
    }

    void set(int i, int j, int val) {
        switch (type) {
            case DIAGONAL:
                if (i == j) {
                    data[i] = val;
                }
                break;
            case TRIDIAGONAL:
                if (i - j == 1) {
                    data[i - 1] = val;
                } else if (i == j) {
                    data[(n - 1) + i] = val;
                } else if (j - i == 1) {
                    data[(2 * n - 1) + i] = val;
                }
                break;
            case LOWER_TRIANGULAR:
                if (i >= j) {
                    data[i * (i + 1) / 2 + j] = val;
                }
                break;
            case UPPER_TRIANGULAR:
                if (i <= j) {
                    data[i * n - (i * (i - 1)) / 2 + (j - i)] = val;
                }
                break;
            case SYMMETRIC:
                if (i >= j) {
                    data[i * (i + 1) / 2 + j] = val;
                }
                break;
        }
    }

    int get(int i, int j) const {
        switch (type) {
            case DIAGONAL:
                return (i == j) ? data[i] : 0;
            case TRIDIAGONAL:
                if (i - j == 1) {
                    return data[i - 1];
                }
                if (i == j) {
                    return data[(n - 1) + i];
                }
                if (j - i == 1) {
                    return data[(2 * n - 1) + i];
                }
                return 0;
            case LOWER_TRIANGULAR:
                return (i >= j) ? data[i * (i + 1) / 2 + j] : 0;
            case UPPER_TRIANGULAR:
                return (i <= j) ? data[i * n - (i * (i - 1)) / 2 + (j - i)] : 0;
            case SYMMETRIC:
                if (i >= j) {
                    return data[i * (i + 1) / 2 + j];
                }
                return data[j * (j + 1) / 2 + i];
        }
        return 0;
    }

    void printCompactStorage() const {
        cout << "Compact 1-D array size: " << data.size()
             << " (vs full " << (n * n) << ")\n"
             << "Compact 1-D elements: ";
        for (size_t i = 0; i < data.size(); ++i) {
            cout << data[i] << (i + 1 < data.size() ? " " : "");
        }
        cout << "\n";
    }

    void displayFullMatrix() const {
        cout << "Reconstructed " << n << "x" << n << " matrix:\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << get(i, j) << (j + 1 < n ? " " : "");
            }
            cout << "\n";
        }
    }

private:
    int n;
    MatrixType type;
    vector<int> data;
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
    int choice = -1;
    while (true) {
        cout << "\n--- Space-Efficient Special Matrices ---\n"
             << "1. Diagonal Matrix\n"
             << "2. Tri-diagonal Matrix\n"
             << "3. Lower Triangular Matrix\n"
             << "4. Upper Triangular Matrix\n"
             << "5. Symmetric Matrix\n"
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
        if (choice < 1 || choice > 5) {
            cout << "Invalid choice. Select between 0 and 5.\n";
            continue;
        }

        int n = 0;
        cout << "Enter matrix dimension n (n >= 1): ";
        if (!readInt(n) || n < 1) {
            cout << "Invalid dimension.\n";
            continue;
        }

        CompactMatrix matrix(n, static_cast<MatrixType>(choice));
        cout << "Enter " << n << "x" << n << " matrix elements:\n";
        bool ok = true;
        for (int i = 0; i < n && ok; ++i) {
            for (int j = 0; j < n; ++j) {
                int val = 0;
                if (!readInt(val)) {
                    ok = false;
                    break;
                }
                matrix.set(i, j, val);
            }
        }
        if (!ok) {
            cout << "Invalid matrix input.\n";
            continue;
        }

        matrix.printCompactStorage();
        matrix.displayFullMatrix();
    }

    return 0;
}
