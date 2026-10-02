#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>
using namespace std;

class Matrix {
    private:
        int n;
        double** a;
    public:
        Matrix(int size = 0);
        Matrix(const Matrix& p);
        ~Matrix();

        friend ostream& operator<< (ostream& out, const Matrix& p);
        friend istream& operator>> (istream& inp, Matrix& p);

        double& operator() (int i, int j);

        Matrix operator+(const Matrix& p) const;
        Matrix operator-(const Matrix& p) const;
        Matrix operator*(const Matrix& p) const;

        Matrix& operator=(const Matrix& p);

        Matrix& operator+=(const Matrix& p);
        int getSize() const { return n; }
};

#endif