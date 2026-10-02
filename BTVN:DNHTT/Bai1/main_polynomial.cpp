#include "Polynomial.h"
#include <iostream>

using namespace std;

int main() {
    cout << "--- NHAP DA THUC P1 ---" << endl;
    Polynomial p1;
    cin >> p1;
    cout << "Da thuc P1 vua nhap: " << p1 << endl;

    cout << "\n--- NHAP DA THUC P2 ---" << endl;
    Polynomial p2;
    cin >> p2;
    cout << "Da thuc P2 vua nhap: " << p2 << endl;

    Polynomial sum = p1 + p2;
    cout << "\nTong P1 + P2 = " << sum << endl;

    Polynomial diff = p1 - p2;
    cout << "Hieu P1 - P2 = " << diff << endl;

    Polynomial p3 = p1; 
    Polynomial p4;
    p4 = p2;            
    cout << "\nDa thuc P3 (copy cua P1): " << p3 << endl;
    cout << "Da thuc P4 (gan bang P2): " << p4 << endl;

    cout << "\nHe so bac 0 cua P1 (P1[0]): " << p1[0] << endl;
    
    p1[0] = 99;
    cout << "Sau khi doi P1[0] = 99, P1 la: " << p1 << endl;

    double x;
    cout << "\nNhap gia tri x de tinh P1(x): ";
    cin >> x;
    cout << "Gia tri cua P1(" << x << ") = " << p1(x) << endl;

    return 0;
}