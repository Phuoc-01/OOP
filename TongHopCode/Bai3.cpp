#include <iostream>
using namespace std;

class Base
{
    int x, y;
    public:
        void SetData(int &, int &);
};

void Base::SetData(int &x, int &y)
{
    this->x = x++;
    this->y = y;
    cout << x << y;
}

int main()
{
    int x = 1;
    int &y = x;
    Base obj;
    obj.SetData(x, y);
    system("pause");
    return 0;
}

// result: 22

/*
this->x = x++  gán giá trị của x (1) cho this->x, sau đó tăng x lên 2
cout << x << y nen la this->x = 1 thi khong anh huong, luc do x da tang len 2, y tham chieu nen cung la 2
*/