#include <iostream>
using namespace std;

class Exam
{
public:
    Exam(int = 0);
    void Func();
private:
    int prop;
};

Exam::Exam(int prop)
{
    this->prop = prop;
}

void Exam::Func()
{
    cout << "Executed"; // neu nhu khong de cap den this thi van chay binh thuong, con neu de cap den this thi se bi loi Runtime error
}

int main()
{
    Exam* ptr = 0; // giong nhu con tro NULL
    ptr->Func(); // giong (*ptr).Func()
    return 0;
}

/// --> result: thong thuong la Runtime error, nhung trong truong hop nay thi van chay binh thuong, khong co loi ==> = executed do trong func khong de cap den this