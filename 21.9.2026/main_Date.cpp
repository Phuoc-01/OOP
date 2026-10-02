#include <iostream>
#include "Date.h"

int main() {
    Date d1(28, 2, 2024);
    std::cout << "Ngay ban dau: " << d1 << "\n";

    std::cout << "++d1: " << ++d1 << "\n";
    std::cout << "Gia tri sau d1++: " << d1 << "\n";
    std::cout << "--d1: " << --d1 << "\n";

    Date d2;
    std::cout << "\nNhap ngay thang nam : ";
    std::cin >> d2;
    std::cout << "Ngay vua nhap: " << d2 << "\n";
    return 0;
}