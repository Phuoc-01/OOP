#include "Matrix.h"
#include <iostream>
using namespace std;

Matrix::Matrix(int size) : n(size){
    if (n <= 0) a = NULL;
    else{
        a = new double* [n];
        for (int i = 0; i<n; i++){
            a[i] = new double [n];
            for (int j = 0; j<n; j++){
                a[i][j] = 0.0;
            }
        }
    }
}

Matrix::Matrix(const Matrix& p): n(p.n){
    if (n <= 0) a = NULL;
    else{
        a = new double* [n];
        for (int i = 0; i<n; i++){
            a[i] = new double [n];
            for (int j = 0; j<n; j++){
                a[i][j] = p.a[i][j];
            }
        }
    }
}

Matrix::~Matrix(){
    if (a != NULL) {
        for (int i = 0; i < n; ++i) {
            delete[] a[i];
        }
        delete[] a;
        a = NULL;
    }
}

ostream& operator<< (ostream& out, const Matrix& p){
    if (p.n == 0) {
        out << "Ma tran rong!";
        return out;
    }
    for (int i = 0; i < p.n; ++i) {
        for (int j = 0; j < p.n; ++j) {
            out << p.a[i][j] << " ";
        }
        out << "\n";
    }
    return out;
}

istream& operator>> (istream& inp, Matrix& p){
    std::cout << "Nhap cap cua ma tran vuong: ";
    inp >> p.n;

    if (p.a != NULL) {
        for (int i = 0; i < p.n; ++i) {
            delete[] p.a[i];
        }
        delete[] p.a;
        p.a = NULL;
    }

    if (p.n > 0) {
        p.a = new double*[p.n];
        for (int i = 0; i < p.n; ++i) {
            p.a[i] = new double[p.n];
        }
    }

    cout << "Nhap cac phan tu cua ma tran (" << p.n << "x" << p.n << "):\n";
    for (int i = 0; i < p.n; ++i) {
        for (int j = 0; j < p.n; ++j) {
            std::cout << "Phan tu [" << i << "][" << j << "]: ";
            inp >> p.a[i][j];
        }
    }
    return inp;
}

double& Matrix::operator() (int i, int j){
    if (i < 0 || i >= n || j < 0 || j >= n) {
        throw out_of_range("Chi so vuot qua kich thuoc ma tran!");
    }
    return a[i][j];
}

Matrix Matrix::operator+(const Matrix& p) const{
    if (n != p.n) {
        cout << " ma tran khac cap\n";
        return Matrix(0);
    }
    
    Matrix res(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            res.a[i][j] = a[i][j] + p.a[i][j];
        }
    }
    return res;
}

Matrix Matrix::operator-(const Matrix& p) const{
    if (n != p.n) {
        cout << "2 ma tran khac cap\n";
        return Matrix(0);
    }
    
    Matrix res(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            res.a[i][j] = a[i][j] - p.a[i][j];
        }
    }
    return res;

}
Matrix Matrix::operator*(const Matrix& p) const{
    if (n != p.n) {
        cout << "2 ma tran khac cap!\n";
        return Matrix(0);
    }
    
    Matrix res(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                res.a[i][j] += a[i][k] * p.a[k][j];
            }
        }
    }
    return res;
}

Matrix& Matrix::operator=(const Matrix& p){
    if (this != &p) {
        if (a != NULL) {
            for (int i = 0; i < n; ++i) {
                delete[] a[i];
            }
            delete[] a;
            a = nullptr;
        }

        n = p.n;
        if (n > 0) {
            a = new double*[n];
            for (int i = 0; i < n; ++i) {
                a[i] = new double[n];
                for (int j = 0; j < n; ++j) {
                    a[i][j] = p.a[i][j];
                }
            }
        }
    }
    return *this;
}

Matrix& Matrix::operator+=(const Matrix& p){
    if (n != p.n) {
        cout << "2 ma tran khac cap\n";
        return *this;
    }
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            a[i][j] += p.a[i][j];
        }
    }
    return *this;
}