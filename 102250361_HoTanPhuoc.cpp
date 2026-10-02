#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;

// Date

class Date{
    private:
        int ngay, thang, nam;
    public:
        Date() : ngay(1), thang(1), nam(2026){}
        Date(int n, int t, int namm) : ngay(n), thang(t), nam(namm){}
        Date(const Date& p) : ngay(p.ngay), thang(p.thang), nam(p.nam){}
        ~Date(){}

        int getNgay() const { return ngay; }
        int getThang() const { return thang; }
        int getNam() const { return nam; }
        void setNgay(int d) { ngay = d; }
        void setThang(int m) { thang = m; }
        void setNam(int y) { nam = y; }

        friend istream& operator>>(istream& is, Date& d) {
            do {
                cout << "  Nhap ngay: "; is >> d.ngay;
                cout << "  Nhap thang: "; is >> d.thang;
                cout << "  Nhap nam: "; is >> d.nam;
                if (d.ngay < 1 || d.ngay > 31 || d.thang < 1 || d.thang > 12 || d.nam < 1900) {
                    cout << "Nhap lai"<<endl;
                }
            } while (d.ngay < 1 || d.ngay > 31 || d.thang < 1 || d.thang > 12 || d.nam < 1900);
            return is;
            }
        friend ostream& operator<<(ostream& out, const Date& d){
            out<<"Ngay thang nam: "<<d.ngay<<"/"<<d.thang<<"/"<<d.nam<<endl;
            return out;
        }
};


// Nhan Vien
class NhanVien{
    private:
        string maNV;
        string tenNV;
        Date ngayvaolam;
        bool gioitinh;
        double hesoluong;
        double luong;
    public:
        NhanVien() : maNV(""), tenNV(""), ngayvaolam(), gioitinh(true), hesoluong(0), luong(0) {}
        NhanVien(string ma, string ten, Date nvl, bool gt, double hsl): maNV(ma), tenNV(ten), ngayvaolam(nvl), gioitinh(gt), hesoluong(hsl), luong(0) {}
        NhanVien(const NhanVien& other) : maNV(other.maNV), tenNV(other.tenNV), ngayvaolam(other.ngayvaolam), gioitinh(other.gioitinh), hesoluong(other.hesoluong), luong(other.luong) {}
        ~NhanVien() {}

        string getMaNV() const { return maNV; }
        string getTenNV() const { return tenNV; }
        Date getNgayVaoLam() const { return ngayvaolam; }
        bool getGioiTinh() const { return gioitinh; }
        double getHeSoLuong() const { return hesoluong; }
        double getLuong() const { return luong; }

        double tinhthamnien() const {
            int namhientai = 2026;
            int thanghientai = 9;
            int ngayhientai = 28;

            int soNam = namhientai - ngayvaolam.getNam();
            if (thanghientai < ngayvaolam.getThang() ||
                (thanghientai == ngayvaolam.getThang() && ngayhientai < ngayvaolam.getNgay())) {
                soNam--;
            }
            if (soNam < 0) soNam = 0;
            return (double)soNam;
        }

        double tinhLuong() {
            double thamnien = tinhthamnien();
            double hesoPC = (thamnien < 5) ? 0.0 : thamnien / 100.0;
            luong = (hesoluong * 2390000.0) * (1 + hesoPC);
            return luong;
        }

        friend istream& operator>>(istream& is, NhanVien& nv) {
            cin.ignore();
            do {
                cout << "  Nhap ma NV (8 ky tu): ";
                getline(is, nv.maNV);
                if (nv.maNV.length() != 8)
                    cout << " Ma NV phai co dung 8 ky tu! Nhap lai."<<endl;
            } while (nv.maNV.length() != 8);

            cout << "  Nhap ten NV: ";
            getline(is, nv.tenNV);

            cout << "  Nhap ngay vao lam: ";
            is >> nv.ngayvaolam;

            int gt;
            cout << "  Nhap gioi tinh (1-Nu, 0-Nam): ";
            is >> gt;
            nv.gioitinh = (gt == 1);

            cout << "  Nhap he so luong: ";
            is >> nv.hesoluong;

            nv.tinhLuong();
            return is;
        }

        friend ostream& operator<<(ostream& os, const NhanVien& nv) {
            os << left << setw(10) << nv.maNV
            << setw(25) << nv.tenNV
            << setw(12) << nv.ngayvaolam
            << setw(8) << (nv.gioitinh ? "Nu" : "Nam")
            << setw(10) << fixed << setprecision(2) << nv.hesoluong
            << setw(10) << (int)nv.tinhthamnien()
            << setw(15) << fixed << setprecision(0) << nv.luong;
            return os;
        }

};

// Linked list

struct Node {
    NhanVien data;
    Node* next;
    Node(const NhanVien& nv) : data(nv), next(nullptr) {}
};

class List{
    private:
        Node* head;
        int size;
    public:
        List() : head(nullptr), size(0) {}

        List(const List& other) : head(nullptr), size(0) {
            Node* cur = other.head;
            while (cur != nullptr) {
                addLast(cur->data);
                cur = cur->next;
            }
        }

        ~List() {
            Node* cur = head;
            while (cur != nullptr) {
                Node* tmp = cur;
                cur = cur->next;
                delete tmp;
            }
            head = nullptr;
        }

        int getSize() const { return size; }

        void addFirst(const NhanVien& nv) {
            Node* p = new Node(nv);
            p->next = head;
            head = p;
            size++;
        }

        void addLast(const NhanVien& nv) {
            Node* p = new Node(nv);
            if (head == nullptr) {
                head = p;
            } else {
                Node* curr = head;
                while (curr->next != nullptr) curr = curr->next;
                curr->next = p;
            }
            size++;
        }

        void addPosition(const NhanVien& nv, int k) {
            if (k < 0 || k > size) {
                cout << "  Vi tri khong hop le!"<<endl;
                return;
            }
            if (k == 0) {
                addFirst(nv);
                return;
            }
            if (k == size) {
                addLast(nv);
                return;
            }
            Node* curr = head;
            for (int i = 0; i < k - 1; i++) curr = curr->next;
            Node* p = new Node(nv);
            p->next = curr->next;
            curr->next = p;
            size++;
        }

        void deleteFirst() {
            if (head == nullptr) {
                cout << "  Danh sach rong!\n";
                return;
            }
            Node* tmp = head;
            head = head->next;
            delete tmp;
            size--;
        }

        void deleteLast() {
            if (head == nullptr) {
                cout << "  Danh sach rong!"<<endl;
                return;
            }
            if (head->next == nullptr) {
                delete head;
                head = nullptr;
                size--;
                return;
            }
            Node* curr = head;
            while (curr->next->next != nullptr) curr = curr->next;
            delete curr->next;
            curr->next = nullptr;
            size--;
        }

        void deletePosition(int k) {
            if (k < 0 || k >= size) {
                cout << "  Vi tri khong hop le!"<<endl;
                return;
            }
            if (k == 0) {
                deleteFirst();
                return;
            }
            Node* curr = head;
            for (int i = 0; i < k - 1; i++) curr = curr->next;
            Node* tmp = curr->next;
            curr->next = tmp->next;
            delete tmp;
            size--;
        }

        NhanVien* operator()(const string& ma) {
            Node* cur = head;
            while (cur != nullptr) {
                if (cur->data.getMaNV() == ma) {
                    return &(cur->data);
                }
                cur = cur->next;
            }
            return nullptr;
        }

        static bool compareMaNV(const NhanVien& a, const NhanVien& b) {
            return a.getMaNV() < b.getMaNV();
        }

        void sapXepChen(bool (*cmp)(const NhanVien&, const NhanVien&)) {
            if (head == nullptr || head->next == nullptr) return;

            Node* sorted = nullptr;
            Node* cur = head;

            while (cur != nullptr) {
                Node* nextNode = cur->next;
                if (sorted == nullptr || cmp(cur->data, sorted->data)) {
                    cur->next = sorted;
                    sorted = cur;
                }
                else {
                    Node* tmp = sorted;
                    while (tmp->next != nullptr && !cmp(cur->data, tmp->next->data)) {
                        tmp = tmp->next;
                    }
                    cur->next = tmp->next;
                    tmp->next = cur;
                }

                cur = nextNode;
            }

            head = sorted;
        }

        NhanVien* timKiemNhiPhan(const string& ma) {
            if (head == nullptr) return nullptr;
            int n = size;
            NhanVien* arr = new NhanVien[n];
            Node* cur = head;
            for (int i = 0; i < n; i++) {
                arr[i] = cur->data;
                cur = cur->next;
            }

            int left = 0, right = n - 1;
            int viTriTimThay = -1;
            while (left <= right) {
                int mid = left + (right - left) / 2;
                if (arr[mid].getMaNV() == ma) {
                    viTriTimThay = mid;
                    break;
                }
                else if (arr[mid].getMaNV() < ma) {
                    left = mid + 1;
                }
                else {
                    right = mid - 1;
                }
            }
            delete[] arr;
            if (viTriTimThay == -1) return nullptr;

            Node* p = head;
            for (int i = 0; i < viTriTimThay; i++) {
                p = p->next;
            }
            return &(p->data);
        }

        NhanVien* timKiemTuanTu(const string& ma) {
            Node* cur = head;
            while (cur != nullptr) {
                if (cur->data.getMaNV() == ma) {
                    return &(cur->data);
                }
                cur = cur->next;
            }
            return nullptr;
        }

        friend ostream& operator<<(ostream& os, const List& lst) {
            if (lst.head == nullptr) {
                os << "  Danh sach rong!\n";
                return os;
            }
            os << left << setw(10) << "Ma NV"
            << setw(25) << "Ten NV"
            << setw(12) << "Ngay Vao"
            << setw(8) << "GT"
            << setw(10) << "HS Luong"
            << setw(10) << "ThamNien"
            << setw(15) << "Luong" << "\n";
            os << string(90, '-') << "\n";
            Node* cur = lst.head;
            while (cur != nullptr) {
                os << cur->data << "\n";
                cur = cur->next;
            }
            return os;
        }
};

void hienThiMenu() {
    cout << "\n========== QUAN LY NHAN VIEN ==========\n";
    cout << "1.  Them nhan vien vao dau danh sach\n";
    cout << "2.  Them nhan vien vao cuoi danh sach\n";
    cout << "3.  Them nhan vien tai vi tri k\n";
    cout << "4.  Xoa nhan vien dau danh sach\n";
    cout << "5.  Xoa nhan vien cuoi danh sach\n";
    cout << "6.  Xoa nhan vien tai vi tri k\n";
    cout << "7.  Tim kiem tuan tu theo ma NV\n";
    cout << "8.  Sap xep danh sach theo ma NV (Insertion Sort)\n";
    cout << "9.  Tim kiem nhi phan theo ma NV (phai sap xep truoc)\n";
    cout << "10. Hien thi danh sach\n";
    cout << "0.  Thoat\n";
    cout << "=======================================\n";
    cout << "Chon: ";
}

void inTieuDeBang() {
    cout << left << setw(10) << "Ma NV"
         << setw(25) << "Ten NV"
         << setw(12) << "Ngay Vao"
         << setw(8)  << "GT"
         << setw(10) << "HS Luong"
         << setw(10) << "ThamNien"
         << setw(15) << "Luong" << "\n";
    cout << string(90, '-') << "\n";
}

int main() {
    List ds;
    int chon;

    do {
        hienThiMenu();
        cin >> chon;

        switch (chon) {
        case 1: {
            NhanVien nv;
            cout << "Nhap thong tin nhan vien:\n";
            cin >> nv;
            ds.addFirst(nv);
            cout << "  => Da them vao DAU danh sach!\n";
            break;
        }
        case 2: {
            NhanVien nv;
            cout << "Nhap thong tin nhan vien:\n";
            cin >> nv;
            ds.addLast(nv);
            cout << "  => Da them vao CUOI danh sach!\n";
            break;
        }
        case 3: {
            NhanVien nv;
            int k;
            cout << "Nhap thong tin nhan vien:\n";
            cin >> nv;
            cout << "Nhap vi tri k (0-based, 0 = dau, " << ds.getSize() << " = cuoi): ";
            cin >> k;
            ds.addPosition(nv, k);
            break;
        }

        case 4:
            ds.deleteFirst();
            cout << "  => Da xoa phan tu DAU danh sach!\n";
            break;

        case 5:
            ds.deleteLast();
            cout << "  => Da xoa phan tu CUOI danh sach!\n";
            break;

        case 6: {
            int k;
            cout << "Nhap vi tri k (0-based, 0.." << ds.getSize() - 1 << "): ";
            cin >> k;
            ds.deletePosition(k);
            break;
        }
        case 7: {
            cin.ignore();
            string ma;
            cout << "Nhap ma NV can tim: ";
            getline(cin, ma);

            NhanVien* kq = ds.timKiemTuanTu(ma);
            if (kq != nullptr) {
                cout << "  => Tim thay nhan vien:\n";
                inTieuDeBang();
                cout << *kq << "\n";
            } else {
                cout << "  => Khong tim thay nhan vien co ma " << ma << "!\n";
            }
            break;
        }

        case 8: {
            ds.sapXepChen(List::compareMaNV);
            cout << "  => Da sap xep theo MA NV TANG DAN (Insertion Sort)!\n";
            break;
        }

        case 9: {
            int chon2;
            cout << "  [!] Tim kiem nhi phan yeu cau danh sach DA SAP XEP theo ma NV.\n";
            cout << "  Ban co muon sap xep ngay bay gio? (1-Có, 0-Không): ";
            cin >> chon2;
            if (chon2 == 1) {
                ds.sapXepChen(List::compareMaNV);
                cout << "  => Da sap xep tang dan theo ma NV!\n";
            }

            cin.ignore();
            string ma;
            cout << "Nhap ma NV can tim: ";
            getline(cin, ma);

            NhanVien* kq = ds.timKiemNhiPhan(ma);
            if (kq != nullptr) {
                cout << "  => Tim thay nhan vien (Binary Search):\n";
                inTieuDeBang();
                cout << *kq << "\n";
            } else {
                cout << "  => Khong tim thay nhan vien co ma " << ma << "!\n";
            }
            break;
        }
        case 10:
            cout << "\n----- DANH SACH NHAN VIEN (" << ds.getSize() << " nguoi) -----\n";
            cout << ds;
            break;

        case 0:
            cout << "Thoat chuong trinh. Tam biet!\n";
            break;

        default:
            cout << "  => Lua chon khong hop le! Vui long chon lai.\n";
        }

    } while (chon != 0);

    return 0;
}