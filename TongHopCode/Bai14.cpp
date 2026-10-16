#include <iostream>
using namespace std;

class Base
{
    int size, *ptr;
public:
    Base(int);
    void Show();
    Base Func(Base);
    ~Base();
};

Base::Base(int s = 0) : size(s), ptr(new int[this->size])
{
    for (int i = 0; i < this->size; i++)
        this->ptr[i] = i;
}

void Base::Show()
{
    for (int i = 0; i < this->size; i++)
        cout << this->ptr[i];
}

Base Base::Func(Base obj)
{
    Base obj1 = obj; // base obj tao ban sao tam thoi, base obj1 = obj tao ban sao cuc bo, sau khi ham ket thuc thi obj1 se bi huy, nhung obj van ton tai --> tro den vung nho da bi huy
    return obj1;
}

Base::~Base()
{
    delete[] this->ptr;
}

int main()
{
    Base obj(10);
    Base obj1 = obj.Func(obj); //lam ptr cung tro den vung nho da bi huy, nen khi goi ham Show thi se bi loi Runtime error
    obj.Show();
    system("pause");
    return 0;
}

//--> result: Runtime error