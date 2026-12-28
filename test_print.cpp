// ============================================================
// Test main for Task 2
// Name: Yassin Hany Ahmed Ibrahim
// ID:   2500703
// Tests: readElement, numberToString, elementToString, printMatrix
// ============================================================
#include "matrix.h"

Matrix m;

int main()
{
    string line;
    complex<float> z;

    cout << "Enter one element: ";
    getline(cin, line);
    if (readElement(trim(line), z))
        cout << elementToString(z) << endl;
    else
        cout << "ERROR" << endl;

    cout << "Enter a matrix: ";
    getline(cin, line);
    if (!readMatrix(line, m) || !printMatrix(m))
        cout << "ERROR" << endl;
    return 0;
}
