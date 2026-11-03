#include <bits/stdc++.h>

using namespace std;

template <class T>
class Matrix{
    private:
        int n; // cap ma tran
        T** a; // cap phat dong

        void tao(int size) {
            if (size <= 0) 
                throw invalid_argument("Cap ma tran phai lon hon 0");
            
            n = size;
            a = new T*[n];
            for (int i = 0; i < n; i++)
                try{
                    a[i] = new T[n]();
                }
                catch (const bad_alloc& e) {
                    huy();
                    throw;
                }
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
            if (i < 0 || i >= n || j < 0 || j >= n)
                throw out_of_range("Chi so ngoai pham vi");

            return a[i][j];
        }

        const T& operator()(int i, int j) const {
            if (i < 0 || i >= n || j < 0 || j >= n)
                throw out_of_range("Chi so ngoai pham vi");

            return a[i][j];
        }

        Matrix<T> operator+(const Matrix<T>& p) const {
            if (n != p.n)
                throw invalid_argument("Khong the cong hai ma tran khac cap");

            Matrix<T> res(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    res.a[i][j] = a[i][j] + p.a[i][j];
            return res;
        }

        Matrix<T> operator-(const Matrix<T>& p) const {
            if (n != p.n)
                throw invalid_argument("Khong the tru hai ma tran khac cap");

            Matrix<T> res(n);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    res.a[i][j] = a[i][j] - p.a[i][j];
            return res;
        }

        Matrix<T> operator*(const Matrix<T>& p) const {
            if (n != p.n)
                throw invalid_argument("Khong the nhan hai ma tran khac cap");
                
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
                    if(!(is >> m.a[i][j])) {
                        throw invalid_argument("Du lieu nhap vao khong hop le");
                    }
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
    try {
        int n;
        cout << "Nhap cap cua ma tran vuong: ";
        cin >> n;

        Matrix<int> A(n), B(n);
        cout << "Nhap ma tran A:\n";  cin >> A;
        cout << "Nhap ma tran B:\n";  cin >> B;

        cout << "Ma tran A:\n" << A;
        cout << "Ma tran B:\n" << B;

        cout << "A + B =\n" << (A + B);
        cout << "A - B =\n" << (A - B);
        cout << "A * B =\n" << (A * B);

        Matrix<int> F;  F = A * B;
        cout << "F = A*B:\n" << F;

        Matrix<int> G(F);
        cout << "Phan tu G(0,0) = " << G(0, 0) << endl;
        G(0, 0) = 999;
        cout << "G sau khi sua:\n" << G;

        cout << "\n--- Kiem tra ngoai le ---\n";

        try {
            cout << G(5, 5) << endl;
        } catch (const out_of_range& e) {
            cout << "Bat out_of_range: " << e.what() << endl;
        }

        try {
            Matrix<int> H(2);
            cout << (G + H) << endl;
        } catch (const length_error& e) {
            cout << "Bat length_error: " << e.what() << endl;
        }

        try {
            Matrix<int> Bad(-3);
        } catch (const invalid_argument& e) {
            cout << "Bat invalid_argument: " << e.what() << endl;
        }

        cout << "\n--- double ---\n";
        Matrix<double> X(2), Y(2);
        X(0,0)=1.5; X(0,1)=2.5; X(1,0)=3.5; X(1,1)=4.5;
        Y(0,0)=0.5; Y(0,1)=1.0; Y(1,0)=1.5; Y(1,1)=2.0;
        cout << "X*Y =\n" << (X * Y);

    } catch (const bad_alloc&) {
        cerr << "Het bo nho!\n";
        return 1;
    } catch (const exception& e) {
        cerr << "Loi: " << e.what() << "\n";
        return 2;
    }
    return 0;
}