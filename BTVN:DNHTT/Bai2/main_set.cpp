#include "Set.h"
#include <iostream>

using namespace std;

int main() {
    int arrA[] = {1, 2, 3, 4, 5};
    Set A(arrA, 5);
    cout << "Tap hop A: " << A << endl;

    int arrB[] = {4, 5, 6, 7};
    Set B(arrB, 4);
    cout << "Tap hop B: " << B << endl;

    A = A + 10;
    cout << "\nA sau khi them 10: " << A << endl;

    A = A - 2;
    cout << "A sau khi xoa 2:  " << A << endl;

    cout << "\nA + B (Hop):  " << A + B << endl;
    cout << "A * B (Giao): " << A * B << endl;
    cout << "A - B (Hieu): " << A - B << endl;

    cout << "\n4 co thuoc A? " << (A(4) ? "Co" : "Khong") << endl;
    cout << "9 co thuoc A? " << (A(9) ? "Co" : "Khong") << endl;

    cout << "\nPhan tu A[0] = " << A[0] << endl;

    return 0;
}