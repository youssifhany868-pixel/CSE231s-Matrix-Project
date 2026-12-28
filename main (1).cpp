#include "matrix.h"

// ============================================================
// Task 4
// Name: Omar Mamdouh Mohammed
// ID:   2500650
// ============================================================

Matrix a, b, c;

// print ERROR and end the program
void error()
{
    cout << "ERROR" << endl;
    exit(0);
}

int main()
{
    string line, op;

    // first matrix
    getline(cin, line);
    if (!readMatrix(line, a))
        error();

    // operator
    getline(cin, op);
    op = trim(op);

    bool ok = false;

    if (op == "+" || op == "-" || op == "*" || op == "/")
    {
        getline(cin, line);
        if (!readMatrix(line, b))
            error();

        if (op == "+")
            ok = add(a, b, c);
        else if (op == "-")
            ok = subtract(a, b, c);
        else if (op == "*")
            ok = multiply(a, b, c);
        else
            ok = divide(a, b, c);
    }
    else if (op == "^")
    {
        getline(cin, line);
        line = trim(line);

        // the power must be digits only
        if (line == "" || line.length() > 9 || line.find_first_not_of("0123456789") != string::npos)
            error();

        int x = atoi(line.c_str());
        if (x == 0)
            error();

        ok = power(a, x, c);
    }
    else if (op == "T")
    {
        ok = transpose(a, c);
    }
    else if (op == "I")
    {
        ok = inverse(a, c);
    }
    else if (op == "D")
    {
        complex<float> det;
        if (!determinant(a, det))
            error();
        cout << elementToString(det) << endl;
        return 0;
    }

    if (!ok || !printMatrix(c))
        error();

    return 0;
}
