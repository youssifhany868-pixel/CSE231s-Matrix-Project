// ============================================================
// Test main for Task 4
// Name: Omar Mamdouh Mohammed
// ID:   2500650
// Tests: divide, and printing ERROR (main is tested by running main.cpp)
// ============================================================
#include "matrix.h"

Matrix a, b, c;

int main()
{
    string line;

    cout << "Enter the first matrix: ";
    getline(cin, line);
    if (!readMatrix(line, a))
    {
        cout << "ERROR" << endl;
        return 0;
    }

    cout << "Enter the second matrix: ";
    getline(cin, line);
    if (!readMatrix(line, b))
    {
        cout << "ERROR" << endl;
        return 0;
    }

    cout << "Divide: ";
    if (!divide(a, b, c) || !printMatrix(c))
        cout << "ERROR" << endl;
    return 0;
}
