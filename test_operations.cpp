// ============================================================
// Test main for Task 3
// Name: Yousef Fadl Feniar Abd El Malek
// ID:   2401778
// Tests: add, subtract, multiply, transpose, power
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

    cout << "Add: ";
    if (!add(a, b, c) || !printMatrix(c))
        cout << "ERROR" << endl;

    cout << "Subtract: ";
    if (!subtract(a, b, c) || !printMatrix(c))
        cout << "ERROR" << endl;

    cout << "Multiply: ";
    if (!multiply(a, b, c) || !printMatrix(c))
        cout << "ERROR" << endl;

    cout << "Transpose of the first: ";
    if (!transpose(a, c) || !printMatrix(c))
        cout << "ERROR" << endl;

    int x;
    cout << "Enter the power: ";
    cin >> x;
    if (!cin || x <= 0 || !power(a, x, c) || !printMatrix(c))
        cout << "ERROR" << endl;
    return 0;
}
