#include<iostream>
using namespace std;

class BaseA
{
public:
    BaseA();
    BaseA(const BaseA&);
    BaseA& operator=(const BaseA&);
};

BaseA::BaseA()
{
    cout << "CBaseA.";
}

BaseA::BaseA(const BaseA& obj)
{
    cout << "CCBaseA.";
}

BaseA& BaseA::operator=(const BaseA& obj)
{
    if (this == &obj)
        return *this;
    cout << "AOBaseA.";
    return *this;
}

class BaseB
{
    BaseA obj;
public:
    BaseB(BaseA&);
};

BaseB::BaseB(BaseA &obj) // phai khoi tao base a obj
{
    this->obj = obj; // phep gan
    cout << "CBaseB."; //goi ham nay
}

int main()
{
    BaseA obj1; // khoi tao lan 1
    BaseB obj2(obj1);
    system("pause");
    return 0;
}

// result: CBaseA.CCBaseA.AOBaseA.CBaseB.