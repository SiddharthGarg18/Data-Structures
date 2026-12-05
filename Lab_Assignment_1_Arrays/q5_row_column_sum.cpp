#include <iostream>
#include <vector>

using namespace std;

int main() {
    int rows = 0;
    int cols = 0;
    cout << "Enter number of rows and columns: ";
    if (!(cin >> rows >> cols) || rows <= 0 || cols <= 0) {
        cout << "Error: Invalid matrix dimensions.\n";
        return 1;
    }

    vector<vector<long long>> mat(rows, vector<long long>(cols, 0));
    cout << "Enter elements of " << rows << "x" << cols << " matrix:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!(cin >> mat[i][j])) {
                cout << "Error: Invalid integer input.\n";
                return 1;
            }
        }
    }

    for (int i = 0; i < rows; ++i) {
        long long rowSum = 0;
        for (int j = 0; j < cols; ++j) {
            rowSum += mat[i][j];
        }
        cout << "Sum of Row " << (i + 1) << ": " << rowSum << "\n";
    }

    for (int j = 0; j < cols; ++j) {
        long long colSum = 0;
        for (int i = 0; i < rows; ++i) {
            colSum += mat[i][j];
        }
        cout << "Sum of Column " << (j + 1) << ": " << colSum << "\n";
    }

    return 0;
}
