#include <iostream>
using namespace std;

class Exam
{
    int prop;
public:
    Exam();
    Exam(int);
    Exam(const Exam&);
    
    // [LỖI] Sai bản chất: Toán tử << không nên là hàm thành viên (member function) 
    ostream& operator<<(ostream&, const Exam);
};

Exam::Exam()
{
}

Exam::Exam(int prop)
    : prop(prop)
{
}

Exam::Exam(const Exam& obj)
{
    this->prop = obj.prop;
}

// [LỖI 3] Lặp lại lỗi cú pháp: Thừa dấu ngoặc đơn '(' và thiếu tên tham số.
// [LỖI 4] Lỗi truy cập: Hàm này không được khai báo là 'friend' trong class, 
// nên không có quyền truy cập vào biến private 'prop' của đối tượng 'obj'.
ostream& operator<<(ostream& o, const Exam obj) 
{
    o << obj.prop;
    return o;
}

int main()
{
    Exam obj1(1);
    Exam obj2 = obj1;
    
    // [LỖI 5] Lỗi ở hàm main: Không tìm thấy toán tử << phù hợp.
    // Vì toán tử được định nghĩa là hàm thành viên, nó yêu cầu cú pháp là: obj2 << cout.
    // Còn hàm toàn cục định nghĩa ở trên thì bị lỗi (như giải thích ở trên) nên không dùng được.
    cout << obj2; 
    return 0;
}


// --> result: Compiler error