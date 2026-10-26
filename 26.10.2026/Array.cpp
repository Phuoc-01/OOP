#include <bits/stdc++.h>
using namespace std;

template <class T>
class IntArray{
private:
    T* arr;
    int size;

public:
    IntArray(): arr(NULL), size(0){}

    IntArray(int n){
        if (n < 0) n = 0;
        this->size = n;
        this->arr = new T[n];
        for (int i = 0; i<n; i++){
            arr[i] = T();
        }
    }

    IntArray(const T a[], int n) {
        if (n < 0) n = 0;
        this->size = n;
        this->arr = new T[n];
        for (int i = 0; i < n; i++) {
            arr[i] = a[i];
        }
    }

    IntArray(const IntArray& p) {
        size = p.size;
        if (size == 0) {
            arr = NULL;
        } else {
            arr = new T[size];
            for (int i = 0; i < size; i++) {
                arr[i] = p.arr[i];
            }
        }
    }

    ~IntArray() {
        if (arr != nullptr) {
            delete[] arr;
            arr = nullptr;
        }
    }

    IntArray& operator=(const IntArray& p) {
        if (this != &p) {
            delete[] arr;
            size = p.size;
            if (size == 0) {
                arr = NULL;
            } else {
                arr = new T[size];
                for (int i = 0; i < size; i++) {
                    arr[i] = p.arr[i];
                }
            }
        }
        return *this;
    }

    T& operator[](int index) {
        if (index < 0 || index >= size) {
            return arr[0]; 
        }
        return arr[index];
    }

    int operator()(T x) {
        for (int i = 0; i < size; i++) {
            if (arr[i] == x) {
                return i;
            }
        }
        return -1;
    }

    friend istream& operator>>(istream& is, IntArray& m) {
        for (int i = 0; i < m.size; i++) {
            is >> m.arr[i];
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const IntArray& m) {
        for (int i = 0; i < m.size; i++) {
            os << m.arr[i]; 
        }
        return os;
    }

    int getSize(){
        return size;
    }

    void sapxep(bool comp = true) {
        for (int i = 0; i < size - 1; i++) {
            for (int j = i + 1; j < size; j++) {
                if (comp) {
                    if (arr[i] > arr[j]) swap(arr[i], arr[j]);
                } else {
                    if (arr[i] < arr[j]) swap(arr[i], arr[j]);
                }
            }
        }
    }
};

struct HocSinh{
    string hoTen;
    string ngaySinh;
    float diemT, diemL, diemH, diemTB;

    friend istream& operator>>(istream& is, HocSinh& hs) {
        is.ignore(); // Xóa bộ đệm tránh trôi dòng
        cout << " - Nhap Ho ten: "; getline(is, hs.hoTen);
        cout << " - Nhap Ngay sinh : "; getline(is, hs.ngaySinh);
        cout << " - Nhap Diem Toan, Ly, Hoa: "; is >> hs.diemT >> hs.diemL >> hs.diemH;
        hs.diemTB = (hs.diemT + hs.diemL + hs.diemH) / 3.0;
        return is;
    }

    friend ostream& operator<<(ostream& os, const HocSinh& hs) {
        os << left << setw(25) << hs.hoTen 
           << setw(15) << hs.ngaySinh 
           << setw(10) << hs.diemT
           << setw(10) << hs.diemL 
           << setw(10) << hs.diemH 
           << setw(10) << fixed << setprecision(2) << hs.diemTB << "\n";
        return os;
    }

    bool operator>(const HocSinh& p) const {
        return this->diemTB > p.diemTB;
    }

    bool operator<(const HocSinh& p) const {
        return this->diemTB < p.diemTB;
    }

    bool operator==(const HocSinh& p) const {
        return this->hoTen == p.hoTen;
    }
};

int main() {
    int n;
    cout << "Nhap so luong hoc sinh: ";
    cin >> n;
    
    IntArray<HocSinh> ds(n);

    cout << "\n=== NHAP DANH SACH HOC SINH ===\n";
    for (int i = 0; i < n; i++) {
        cout << "Hoc sinh thu " << i + 1 << ":\n";
        cin >> ds[i];
    }

    cout << "\n=== DANH SACH HOC SINH BAN DAU ===\n";
    cout << left << setw(25) << "Ho Ten" 
         << setw(15) << "Ngay Sinh" 
         << setw(10) << "Toan" 
         << setw(10) << "Ly" 
         << setw(10) << "Hoa" 
         << setw(10) << "DTB" << "\n";
    cout << ds;

    ds.sapxep(true); 
    cout << "\n=== DANH SACH SAU KHI SAP XEP TANG DAN THEO DTB ===\n";
    cout << left << setw(25) << "Ho Ten" 
         << setw(15) << "Ngay Sinh" 
         << setw(10) << "Toan" 
         << setw(10) << "Ly" 
         << setw(10) << "Hoa" 
         << setw(10) << "DTB" << "\n";
    cout << ds;

    cout << "\n=== TIM KIEM HOC SINH THEO TEN ===\n";
    HocSinh hsCanTim;
    cout << "Nhap ten hoc sinh can tim: ";
    getline(cin, hsCanTim.hoTen);
    
    int viTri = ds(hsCanTim);
    if (viTri != -1) {
        cout << "Tim thay tai vi tri thu " << viTri + 1 << ":\n";
        cout << left << setw(25) << "Ho Ten" 
             << setw(15) << "Ngay Sinh" 
             << setw(10) << "Toan" 
             << setw(10) << "Ly" 
             << setw(10) << "Hoa" 
             << setw(10) << "DTB" << "\n";
        cout << ds[viTri] << "\n";
    } else {
        cout << "Khong tim thay hoc sinh nay!\n";
    }

    return 0;
}