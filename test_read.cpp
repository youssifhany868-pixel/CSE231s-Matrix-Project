// ============================================================
// Test main for Task 1
// Name: Youssif Hany Anwer Abd El Rahman
// ID:   2500683
// Tests: class Matrix, trim, readMatrix, determinant
// ============================================================
#include "matrix.h"

Matrix m;

int main()
{
    string line;

    cout << "Enter a matrix: ";
    getline(cin, line);
    if (!readMatrix(line, m))
    {
        cout << "ERROR" << endl;
        return 0;
    }

    cout << "size: " << m.rows << " x " << m.cols << endl;

    complex<float> det;
    if (determinant(m, det))
        cout << "determinant: " << elementToString(det) << endl;
    else
        cout << "ERROR" << endl;
    return 0;
}
