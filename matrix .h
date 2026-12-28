#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <complex>
#include <cstdlib>
#include <cmath>

using namespace std;

// functions used before they are written below
bool readElement(string s, complex<float> &value);
complex<double> eliminate(complex<double> t[100][200], int n, int width);
class Matrix;
bool inverse(Matrix &a, Matrix &c);


// ============================================================
// Task 1
// Name: Youssif Hany Anwer Abd El Rahman
// ID:   2500683
// ============================================================

class Matrix
{
public:
    int rows;
    int cols;
    complex<float> data[100][100];   // each element has real and imaginary parts
};

// remove spaces from the start and the end of a line
string trim(string s)
{
    while (s.length() > 0 && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r'))
        s.erase(0, 1);
    while (s.length() > 0 && (s[s.length() - 1] == ' ' || s[s.length() - 1] == '\t' || s[s.length() - 1] == '\r'))
        s.erase(s.length() - 1, 1);
    return s;
}

// read a matrix like [1 2;3 4]
bool readMatrix(string line, Matrix &m)
{
    line = trim(line);
    int len = line.length();

    if (len < 3 || line[0] != '[' || line[len - 1] != ']')
        return false;

    line = line.substr(1, len - 2);   // remove the brackets
    line = line + ";";                // so every row ends with ;

    m.rows = 0;
    m.cols = 0;
    string row = "";

    for (int k = 0; k < (int)line.length(); k++)
    {
        if (line[k] != ';')
        {
            row = row + line[k];
            continue;
        }

        // we have a complete row
        if (m.rows == 100)
            return false;

        stringstream ss(row);
        string word;
        int count = 0;

        while (ss >> word)
        {
            if (count == 100)
                return false;
            if (!readElement(word, m.data[m.rows][count]))
                return false;
            count++;
        }

        if (count == 0)
            return false;             // empty row

        if (m.rows == 0)
            m.cols = count;
        else if (count != m.cols)
            return false;             // rows have different sizes

        m.rows++;
        row = "";
    }
    return true;
}

bool determinant(Matrix &a, complex<float> &det)
{
    if (a.rows != a.cols)
        return false;

    static complex<double> t[100][200];
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            t[i][j] = a.data[i][j];

    complex<double> d = eliminate(t, a.rows, a.rows);
    det = complex<float>(d.real(), d.imag());
    return isfinite(det.real()) && isfinite(det.imag());
}


// ============================================================
// Task 2
// Name: Yassin Hany Ahmed Ibrahim
// ID:   2500703
// ============================================================

// read one element like: 5  -2.5  3i  -i  4+2i
bool readElement(string s, complex<float> &value)
{
    // only these characters are allowed
    if (s.find_first_not_of("0123456789.+-ie") != string::npos)
        return false;

    if (s == "i" || s == "+i") { value = complex<float>(0, 1);  return true; }
    if (s == "-i")             { value = complex<float>(0, -1); return true; }

    const char *start = s.c_str();
    char *end;
    float first = strtod(start, &end);   // end points after the number
    if (end == start)
        return false;                    // no number

    string rest = end;
    if (rest == "")   { value = complex<float>(first, 0);  return true; }
    if (rest == "i")  { value = complex<float>(0, first);  return true; }
    if (rest == "+i") { value = complex<float>(first, 1);  return true; }
    if (rest == "-i") { value = complex<float>(first, -1); return true; }

    // the rest must be like +2i or -2i
    if (rest[0] != '+' && rest[0] != '-')
        return false;

    const char *start2 = rest.c_str();
    char *end2;
    float second = strtod(start2, &end2);
    if (end2 == start2 || string(end2) != "i")
        return false;

    value = complex<float>(first, second);
    return true;
}

// change a number to string with 4 decimal places at most
string numberToString(float x)
{
    ostringstream ss;
    if (fabs(x) >= 1000)
        ss << fixed << setprecision(2) << x;
    else
        ss << fixed << setprecision(4) << x;
    string s = ss.str();

    // remove extra zeros, example: 2.5000 becomes 2.5
    while (s[s.length() - 1] == '0')
        s.erase(s.length() - 1, 1);
    if (s[s.length() - 1] == '.')
        s.erase(s.length() - 1, 1);

    if (s == "-0")
        s = "0";
    return s;
}

string elementToString(complex<float> z)
{
    string re = numberToString(z.real());
    string im = numberToString(z.imag());

    if (im == "0")
        return re;

    if (im == "1")
        im = "";
    if (im == "-1")
        im = "-";
    im = im + "i";

    if (re == "0")
        return im;

    if (im[0] == '-')
        return re + im;
    return re + "+" + im;
}

// returns false if a number became too big for float
bool printMatrix(Matrix &m)
{
    for (int i = 0; i < m.rows; i++)
        for (int j = 0; j < m.cols; j++)
            if (!isfinite(m.data[i][j].real()) || !isfinite(m.data[i][j].imag()))
                return false;

    cout << "[";
    for (int i = 0; i < m.rows; i++)
    {
        for (int j = 0; j < m.cols; j++)
        {
            cout << elementToString(m.data[i][j]);
            if (j < m.cols - 1)
                cout << " ";
        }
        if (i < m.rows - 1)
            cout << ";";
    }
    cout << "]" << endl;
    return true;
}


// ============================================================
// Task 3
// Name: Yousef Fadl Feniar Abd El Malek
// ID:   2401778
// ============================================================

bool add(Matrix &a, Matrix &b, Matrix &c)
{
    if (a.rows != b.rows || a.cols != b.cols)
        return false;

    c.rows = a.rows;
    c.cols = a.cols;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            c.data[i][j] = a.data[i][j] + b.data[i][j];
    return true;
}

bool subtract(Matrix &a, Matrix &b, Matrix &c)
{
    if (a.rows != b.rows || a.cols != b.cols)
        return false;

    c.rows = a.rows;
    c.cols = a.cols;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            c.data[i][j] = a.data[i][j] - b.data[i][j];
    return true;
}

// c must not be the same matrix as a or b
bool multiply(Matrix &a, Matrix &b, Matrix &c)
{
    if (a.cols != b.rows)
        return false;

    c.rows = a.rows;
    c.cols = b.cols;
    for (int i = 0; i < a.rows; i++)
    {
        for (int j = 0; j < b.cols; j++)
        {
            complex<float> sum = 0;
            for (int k = 0; k < a.cols; k++)
                sum = sum + a.data[i][k] * b.data[k][j];
            c.data[i][j] = sum;
        }
    }
    return true;
}

bool transpose(Matrix &a, Matrix &c)
{
    c.rows = a.cols;
    c.cols = a.rows;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
            c.data[j][i] = a.data[i][j];
    return true;
}

bool power(Matrix &a, int x, Matrix &result)
{
    if (a.rows != a.cols)
        return false;

    static Matrix base, temp;
    base = a;

    // start with the identity matrix
    result.rows = a.rows;
    result.cols = a.cols;
    for (int i = 0; i < a.rows; i++)
        for (int j = 0; j < a.cols; j++)
        {
            if (i == j)
                result.data[i][j] = 1;
            else
                result.data[i][j] = 0;
        }

    // square the base and halve x each time (much faster for big x)
    while (x > 0)
    {
        if (x % 2 == 1)
        {
            multiply(result, base, temp);
            result = temp;
        }
        multiply(base, base, temp);
        if (x > 1)
            base = temp;
        x = x / 2;
    }
    return true;
}


// ============================================================
// Task 4
// Name: Omar Mamdouh Mohammed
// ID:   2500650
// ============================================================

// A / B = A * inverse of B
bool divide(Matrix &a, Matrix &b, Matrix &c)
{
    static Matrix inv;
    if (!inverse(b, inv))
        return false;
    return multiply(a, inv, c);
}


// ============================================================
// Task 5
// Name: Mohamed Samy Aid
// ID:   2500456
// ============================================================

// Gauss elimination on a big table: the matrix, and beside it extra columns.
// Returns the determinant (0 means the matrix is singular)
complex<double> eliminate(complex<double> t[100][200], int n, int width)
{
    // biggest value in each row, to know if a number is almost zero
    double biggest[100];
    for (int i = 0; i < n; i++)
    {
        biggest[i] = 0;
        for (int j = 0; j < n; j++)
            if (abs(t[i][j]) > biggest[i])
                biggest[i] = abs(t[i][j]);
    }

    complex<double> det = 1;

    for (int col = 0; col < n; col++)
    {
        // find the biggest usable element in this column
        int p = -1;
        for (int r = col; r < n; r++)
        {
            if (abs(t[r][col]) > 0.000001 * biggest[r])
                if (p == -1 || abs(t[r][col]) > abs(t[p][col]))
                    p = r;
        }

        if (p == -1)
            return 0;

        // swap the two rows
        if (p != col)
        {
            for (int j = 0; j < width; j++)
            {
                complex<double> x = t[p][j];
                t[p][j] = t[col][j];
                t[col][j] = x;
            }
            double y = biggest[p];
            biggest[p] = biggest[col];
            biggest[col] = y;
            det = -det;
        }

        det = det * t[col][col];

        // divide the row so the diagonal becomes 1
        complex<double> d = t[col][col];
        for (int j = 0; j < width; j++)
            t[col][j] = t[col][j] / d;

        // make the other elements in this column zero
        for (int r = 0; r < n; r++)
        {
            if (r == col)
                continue;
            complex<double> f = t[r][col];
            for (int j = 0; j < width; j++)
                t[r][j] = t[r][j] - f * t[col][j];

            double noise = abs(f) * biggest[col] / abs(d);
            if (r > col && noise > biggest[r])
                biggest[r] = noise;
        }
    }
    return det;
}

bool inverse(Matrix &a, Matrix &c)
{
    if (a.rows != a.cols)
        return false;

    int n = a.rows;
    static complex<double> t[100][200];

    // put the matrix on the left and the identity on the right
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
        {
            t[i][j] = a.data[i][j];
            if (i == j)
                t[i][n + j] = 1;
            else
                t[i][n + j] = 0;
        }

    if (eliminate(t, n, 2 * n) == complex<double>(0, 0))
        return false;

    c.rows = n;
    c.cols = n;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c.data[i][j] = complex<float>(t[i][n + j].real(), t[i][n + j].imag());
    return true;
}

#endif
