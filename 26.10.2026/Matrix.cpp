#include <bits/stdc++.h>

using namespace std;

template <class T>
class Matrix{
    private:
        int n; // cap ma tran
        T** a; // cap phat dong

        void tao(int size) {
            n = size;
            a = new T*[n];
            for (int i = 0; i < n; i++)
                a[i] = new T[n]();
        }

        void huy() {
            if (a != nullptr) {
                for (int i = 0; i < n; i++)
                    delete[] a[i];
                delete[] a;
                a = nullptr;
            }
        }
    public:
        Matrix(int s = 1){
            if (s <= 0 ) s = 1;
            tao(s);
        }

        Matrix(const Matrix<T>& p) {
            tao(p.n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    a[i][j] = p.a[i][j];
        }

        ~Matrix() {
            huy();
        }

        Matrix<T>& operator=(const Matrix<T>& p) {
            if (this != &p) {
                huy();
                tao(p.n);
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        a[i][j] = p.a[i][j];
            }
            return *this;
        }

        T& operator()(int i, int j) {
            if (i < 0 || i >= n || j < 0 || j >= n) return a[0][0];
            return a[i][j];
        }

        const T& operator()(int i, int j) const {
            if (i < 0 || i >= n || j < 0 || j >= n) return a[0][0];
            return a[i][j];
        }

        Matrix<T> operator+(const Matrix<T>& p) const {
            if (n != p.n) return Matrix<T>(1);
            Matrix<T> res(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    res.a[i][j] = a[i][j] + p.a[i][j];
            return res;
        }

        Matrix<T> operator-(const Matrix<T>& p) const {
            if (n != p.n) return Matrix<T>(1);
            Matrix<T> res(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    res.a[i][j] = a[i][j] - p.a[i][j];
            return res;
        }

        Matrix<T> operator*(const Matrix<T>& p) const {
            if (n != p.n) return Matrix<T>(1);
            Matrix<T> res(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    T sum = T();
                    for (int k = 0; k < n; k++)
                        sum += a[i][k] * p.a[k][j];
                    res.a[i][j] = sum;
                }
            return res;
        }

        friend istream& operator>>(istream& is, Matrix<T>& m) {
            for (int i = 0; i < m.n; i++)
                for (int j = 0; j < m.n; j++) {
                    cout << "a[" << i << "][" << j << "] = ";
                    is >> m.a[i][j];
                }
            return is;
        }

        friend ostream& operator<<(ostream& os, const Matrix<T>& m) {
            for (int i = 0; i < m.n; i++) {
                for (int j = 0; j < m.n; j++)
                    os << setw(6) << m.a[i][j] << " ";
                os << endl;
            }
            return os;
        }

};

int main() {
    int n;
    cout << "Nhap cap cua ma tran vuong: ";
    cin >> n;

    Matrix<int> A(n), B(n);
    cout << "Nhap ma tran A:\n";
    cin >> A;
    cout << "Nhap ma tran B:\n";
    cin >> B;

    cout << "Ma tran A:\n" << A;
    cout << "Ma tran B:\n" << B;

    Matrix<int> C = A + B;
    cout << "A + B =\n" << C;

    Matrix<int> D = A - B;
    cout << "A - B =\n" << D;

    Matrix<int> E = A * B;
    cout << "A * B =\n" << E;

    Matrix<int> F;
    F = E;
    cout << "F = E (toan tu gan):\n" << F;

    Matrix<int> G(E);
    cout << "G(E) (ham dung sao chep):\n" << G;

    cout << "Phan tu G(0,0) = " << G(0, 0) << endl;
    G(0, 0) = 999;
    cout << "Sau khi gan G(0,0)=999, ma tran G:\n" << G;

    cout << "--- Minh hoa voi kieu double ---\n";
    Matrix<double> X(2), Y(2);
    X(0,0) = 1.5; X(0,1) = 2.5;
    X(1,0) = 3.5; X(1,1) = 4.5;
    Y(0,0) = 0.5; Y(0,1) = 1.0;
    Y(1,0) = 1.5; Y(1,1) = 2.0;
    cout << "Ma tran X (double):\n" << X;
    cout << "Ma tran Y (double):\n" << Y;
    cout << "X * Y =\n" << (X * Y);
    return 0;
}