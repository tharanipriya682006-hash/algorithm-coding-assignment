#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter the size of the matrix (n): ";
    cin >> n;

    int matrix[100][100]; // Assuming n <= 100

    // Input the matrix values
    cout << "Enter the elements of the matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    int row, col;
    cout << "Enter the row number (i): ";
    cin >> row;
    cout << "Enter the column number (j): ";
    cin >> col;

    // Check if the indices are valid
    if (row >= 1 && row <= n && col >= 1 && col <= n) {
        cout << "Value at position (" << row << ", " << col << ") is: "
             << matrix[row - 1][col - 1] << endl;
    } else {
        cout << "Error: Invalid row or column number." << endl;
    }

    return 0;
}

