#include <iostream>
using namespace std;

class Base
{
    int x;
public:
    Base(int = 1);
    friend int operator,(Base&, int);
};

Base::Base(int x) : x(x)
{ }

int operator,(Base& o, int x)
{
    return x;
}

int main()
{
    Base obj;
    int x = 2;
    cout << operator,(obj, x); //toan tu dich bit << uu tien cao hon , ==> hieu nham phna tich thanh << operator roi moi ,(obj, x)  
    system("pause");
    return 0;
}

// --> compiler error