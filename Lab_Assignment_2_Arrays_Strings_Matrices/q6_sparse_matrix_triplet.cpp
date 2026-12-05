#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

using namespace std;

struct Triplet {
    int row;
    int col;
    int val;
};

class SparseMatrix {
public:
    int rows;
    int cols;
    vector<Triplet> terms;

    SparseMatrix(int r = 0, int c = 0) : rows(r), cols(c) {}

    void normalize() {
        sort(terms.begin(), terms.end(), [](const Triplet& a, const Triplet& b) {
            if (a.row != b.row) {
                return a.row < b.row;
            }
            return a.col < b.col;
        });

        vector<Triplet> merged;
        for (const Triplet& t : terms) {
            if (t.val == 0) {
                continue;
            }
            if (!merged.empty() && merged.back().row == t.row && merged.back().col == t.col) {
                merged.back().val += t.val;
                if (merged.back().val == 0) {
                    merged.pop_back();
                }
            } else {
                merged.push_back(t);
            }
        }
        terms.swap(merged);
    }

    /**
     * (a) Fast transpose in O(cols + terms.size()).
     */
    SparseMatrix transpose() const {
        SparseMatrix result(cols, rows);
        if (terms.empty()) {
            return result;
        }

        vector<int> colCount(cols, 0);
        for (const Triplet& t : terms) {
            ++colCount[t.col];
        }

        vector<int> startPos(cols, 0);
        for (int c = 1; c < cols; ++c) {
            startPos[c] = startPos[c - 1] + colCount[c - 1];
        }

        result.terms.resize(terms.size());
        for (const Triplet& t : terms) {
            int pos = startPos[t.col]++;
            result.terms[pos] = {t.col, t.row, t.val};
        }
        return result;
    }

    /**
     * (b) Sparse matrix addition using sorted triplet merge.
     */
    bool add(const SparseMatrix& other, SparseMatrix& out) const {
        if (rows != other.rows || cols != other.cols) {
            return false;
        }
        out = SparseMatrix(rows, cols);
        size_t i = 0;
        size_t j = 0;

        while (i < terms.size() && j < other.terms.size()) {
            const Triplet& a = terms[i];
            const Triplet& b = other.terms[j];

            if (a.row < b.row || (a.row == b.row && a.col < b.col)) {
                out.terms.push_back(a);
                ++i;
            } else if (b.row < a.row || (b.row == a.row && b.col < a.col)) {
                out.terms.push_back(b);
                ++j;
            } else {
                int sum = a.val + b.val;
                if (sum != 0) {
                    out.terms.push_back({a.row, a.col, sum});
                }
                ++i;
                ++j;
            }
        }
        while (i < terms.size()) {
            out.terms.push_back(terms[i++]);
        }
        while (j < other.terms.size()) {
            out.terms.push_back(other.terms[j++]);
        }
        return true;
    }

    /**
     * (c) Sparse matrix multiplication via transpose of B.
     */
    bool multiply(const SparseMatrix& other, SparseMatrix& out) const {
        if (cols != other.rows) {
            return false;
        }
        out = SparseMatrix(rows, other.cols);
        if (terms.empty() || other.terms.empty()) {
            return true;
        }

        SparseMatrix bt = other.transpose();

        size_t i = 0;
        while (i < terms.size()) {
            int r = terms[i].row;
            size_t rowEndA = i;
            while (rowEndA < terms.size() && terms[rowEndA].row == r) {
                ++rowEndA;
            }

            size_t j = 0;
            while (j < bt.terms.size()) {
                int c = bt.terms[j].row;
                size_t rowEndBT = j;
                while (rowEndBT < bt.terms.size() && bt.terms[rowEndBT].row == c) {
                    ++rowEndBT;
                }

                long long dot = 0;
                size_t p = i;
                size_t q = j;
                while (p < rowEndA && q < rowEndBT) {
                    if (terms[p].col < bt.terms[q].col) {
                        ++p;
                    } else if (bt.terms[q].col < terms[p].col) {
                        ++q;
                    } else {
                        dot += static_cast<long long>(terms[p].val) * bt.terms[q].val;
                        ++p;
                        ++q;
                    }
                }
                if (dot != 0) {
                    out.terms.push_back({r, c, static_cast<int>(dot)});
                }
                j = rowEndBT;
            }
            i = rowEndA;
        }
        return true;
    }

    void printTriplets(const char* title) const {
        cout << title << " (" << rows << "x" << cols
             << ", non-zero count = " << terms.size() << "):\n";
        cout << "Row  Col  Val\n";
        for (const Triplet& t : terms) {
            cout << t.row << "    " << t.col << "    " << t.val << "\n";
        }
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

bool readSparseMatrix(SparseMatrix& mat, const char* name) {
    int rows = 0, cols = 0, nnz = 0;
    cout << "Enter rows, cols, and non-zero count for " << name << ": ";
    if (!readInt(rows) || !readInt(cols) || !readInt(nnz) ||
        rows <= 0 || cols <= 0 || nnz < 0) {
        cout << "Invalid matrix dimensions or non-zero count.\n";
        return false;
    }
    mat = SparseMatrix(rows, cols);
    if (nnz > 0) {
        cout << "Enter " << nnz << " triplets (row col val, 0-based indices):\n";
        for (int i = 0; i < nnz; ++i) {
            int r = 0, c = 0, v = 0;
            if (!readInt(r) || !readInt(c) || !readInt(v) ||
                r < 0 || r >= rows || c < 0 || c >= cols) {
                cout << "Invalid triplet entry.\n";
                return false;
            }
            mat.terms.push_back({r, c, v});
        }
    }
    mat.normalize();
    return true;
}

int main() {
    int choice = -1;
    while (true) {
        cout << "\n--- Sparse Matrix (Triplet) Menu ---\n"
             << "1. Transpose of a matrix\n"
             << "2. Addition of two matrices\n"
             << "3. Multiplication of two matrices\n"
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

        if (choice == 1) {
            SparseMatrix a;
            if (readSparseMatrix(a, "Matrix")) {
                a.transpose().printTriplets("Transpose");
            }
        } else if (choice == 2) {
            SparseMatrix a, b, sum;
            if (readSparseMatrix(a, "Matrix A") && readSparseMatrix(b, "Matrix B")) {
                if (a.add(b, sum)) {
                    sum.printTriplets("Sum (A + B)");
                } else {
                    cout << "Addition not possible: dimensions do not match.\n";
                }
            }
        } else if (choice == 3) {
            SparseMatrix a, b, prod;
            if (readSparseMatrix(a, "Matrix A") && readSparseMatrix(b, "Matrix B")) {
                if (a.multiply(b, prod)) {
                    prod.printTriplets("Product (A * B)");
                } else {
                    cout << "Multiplication not possible: cols(A) != rows(B).\n";
                }
            }
        } else {
            cout << "Invalid choice. Select between 0 and 3.\n";
        }
    }
    return 0;
}
