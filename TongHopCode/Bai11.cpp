#include <iostream>
using namespace std;

class ExamA
{
public:
    virtual ~ExamA();
    void operator delete[](void*, size_t);
};

ExamA::~ExamA()
{
    cout << "Destructor Exam A" << endl;
}

void ExamA::operator delete[](void* ptr, size_t)
{
    cout << "Operator delete[] ExamA" << endl;
    delete[] ptr;
}

class ExamB : public ExamA
{
public:
    void operator delete[](void*, size_t);
};

void ExamB::operator delete[](void* ptr, size_t)
{
    cout << "Operator delete[] ExamB" << endl;
    delete[] ptr;
}

int main()
{
    ExamA* ptr = new ExamB[3]; // tao 3 doi tuong ExamB va tra ve con tro kieu ExamA
    delete[] ptr; // goi ham operator delete[] cua ExamA, sau do goi ham destructor cua ExamB va ExamA
    return 0;
}

/*
    Result:
    Destructor Exam A
    Destructor Exam A
    Destructor Exam A
    Operator delete[] ExamA
*/

// giai thich: truoc khi delete ptr, con tro ptr se duoc ep kieu sang kieu ExamB, nen khi goi ham delete[] thi se goi ham operator delete[] cua ExamA, sau do goi ham destructor cua ExamB va ExamA