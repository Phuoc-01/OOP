#include "List.h"
#include <iostream>
using namespace std;




int main (){
    List l1;
    l1.insertTop(5);
    l1.insertTop(3);
    l1.insertLast(7);
    l1.insertAfter(5, 6);
    l1.display();
    l1.deleteAt(2);
    l1.display();
    l1.sort(ascending);
    l1.display();
    if (l1.find(6)) {
        cout << "da thay" << endl;
    } else {
        cout <<"khong thay" << endl;
    }

    List l2(l1);
    l2.insertTop(2025);
    l2.insertLast(2026);
    l2.display();
    l2.getValue(1);
    l2.sort(descending);
    l2.display();
}