#include "Matrix.h"
#include <iostream>

using namespace std;

int main() {
    Matrix A, B;
    
    cout << "--- NHAP MA TRAN A ---\n";
    cin >> A;
    cout << "Ma tran A:\n" << A << endl;

    cout << "--- NHAP MA TRAN B ---\n";
    cin >> B;
    cout << "Ma tran B:\n" << B << endl;

    cout << "--- A + B ---\n" << A + B << endl;
    cout << "--- A - B ---\n" << A - B << endl;
    cout << "--- A * B ---\n" << A * B << endl;

    cout << "Phan tu A(0,0) = " << A(0, 0) << endl;
    A(0, 0) = 99.5;
    cout << "Sau khi doi A(0,0) = 99.5:\n" << A << endl;

    Matrix C = A;
    C += B;
    cout << "--- C = A, sau do C += B ---\n" << C << endl;

    Matrix D;
    D = A;
    cout << "--- D = A ---\n" << D << endl;

    return 0;
}