#include <iostream>
using namespace std;

class Exam
{
    int var;
public:
    Exam(int = 0);
    int getVar();
    ~Exam();
};

Exam::Exam(int x = 0)
    : var(var) // 1 loi
{
}

int Exam::getVar()
{
    return this->var;
}

Exam::~Exam()
{
}

int main()
{
    const Exam obj;
    cout << obj.getVar(); // 2 loi
    return 0;
}

//--> result: compiler error