#include <iostream>
using namespace std;

class Base
{
    int x;
public:
    Base(int = 1);
    int operator,(int);
};

Base::Base(int x) : x(x)
{ }

int Base::operator,(int x) //nap chong toan tu , tra ve gia tri x
{
    return x;
}

int main()
{
    Base obj;
    int x = 2;
    cout << (obj, x);
    system("pause");
    return 0;
}

// --> result: 2