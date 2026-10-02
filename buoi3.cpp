#include <iostream>
#include "point.h"
using namespace std;


int main(){
    Point p1, p2;
    p1.input(2,3);
    p2.input(5,6);
    p1.display();
    p2.display();
    return 0;
}