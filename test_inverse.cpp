// ============================================================
// Test main for Task 5
// Name: Mohamed Samy Aid
// ID:   2500456
// Tests: eliminate, inverse
// ============================================================
#include "matrix.h"

Matrix a, c;

int main()
{
    string line;

    cout << "Enter a matrix: ";
    getline(cin, line);
    if (!readMatrix(line, a))
    {
        cout << "ERROR" << endl;
        return 0;
    }

    if (a.rows != a.cols)
    {
        cout << "ERROR" << endl;
        return 0;
    }

    static complex<double> t[100][200];
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            t[i][j] = a.data[i][j];
    complex<double> d = eliminate(t, a.rows, a.rows);
    cout << "Determinant from eliminate: " << elementToString(complex<float>(d.real(), d.imag())) << endl;

    cout << "Inverse: ";
    if (!inverse(a, c) || !printMatrix(c))
        cout << "ERROR" << endl;
    return 0;
}
