#include <iostream>
using namespace std;

class Exam
{
    int var1, var2;
public:
    Exam(int);
    ~Exam();
    void Func();
};

Exam::Exam(int var1) : var1(var2 + 1), var2(var1 + 1) //var 2 chua duoc khoi tao nen khi khoi tao var1 thi var2 chua co gia tri --> rac
{
}

Exam::~Exam()
{
}

void Exam::Func()
{
    cout << this->var1 << this->var2;
}

int main()
{
    Exam obj(5);
    obj.Func();
    return 0;
}

//--> result: 2 gia tri rac