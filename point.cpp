#include <iostream>
#include "point.h"
using namespace std;

void Point::input(int x, int y){
    this->x = x;
    this->y = y;
}

void Point::display(){
    cout<<"("<<x<<","<<y<<")"<<endl;
}