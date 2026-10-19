#include <iostream>
#include <string>
using namespace std;

class PhuongTien{
    private:
        string maPT;
        string tenPT;
        double giaBan;
    public:
        PhuongTien(): maPT(""), tenPT(""), giaBan(0){}
        PhuongTien(string ma, string ten, double gia): maPT(ma), tenPT(ten), giaBan(gia){}
        virtual ~PhuongTien(){}
        virtual void nhap(){
            cout<<"Nhap thong tin ma, ten va gia ban"<<endl;
            cout << "Nhap ma PT: ";
            getline(cin, maPT);
            cout << "Nhap ten PT: ";
            getline(cin, tenPT);
            cout << "Nhap gia ban: ";
            cin >> giaBan;
            cin.ignore();
        }

        virtual void xuat(){
            cout<<"Ma Phuong Tien: "<<maPT<<endl;
            cout<<"Ten Phuong Tien: "<<tenPT<<endl;
            cout<<"Gia Ban: "<<giaBan<<endl;
        }

        double getGiaBan(){
            return this->giaBan;
        }
};

class XeOto : public PhuongTien {
    private:
        int soChoNgoi;
        string kieuDongCo;
    public:
        XeOto(){}
        XeOto(string ma, string ten, double gia, int soCho, string kieu) : PhuongTien(ma,ten,gia), soChoNgoi(soCho), kieuDongCo(kieu){}

        void nhap() override {
            PhuongTien::nhap();
            cout<<"Nhap so cho ngoi: ";
            cin>>soChoNgoi;
            cout<<"Nhap kieu dong co: ";
            cin.ignore();
            getline(cin, kieuDongCo);
        }

        void xuat() override {
            cout<<"=====Xe Oto=====\n";
            PhuongTien::xuat();
            cout<<"So Cho Ngoi: "<<soChoNgoi<<endl;
            cout<<"Kieu Dong Co: "<<kieuDongCo<<endl;
        }
};

class XeMay : public PhuongTien{
    private:
        double dungTich;
        string loaiXe;
    public:
        XeMay(){}
        XeMay(string ma, string ten, double gia, double dt, string lx): PhuongTien(ma,ten,gia), dungTich(dt), loaiXe(lx) {}
        
        void xuat() override {
            cout<<"=====Xe May=====\n"; 
            PhuongTien::xuat();
            cout<<"Dung Tich: "<<dungTich<<endl;
            cout<<"Loai Xe: "<<endl;
        }

        void nhap() override {
            PhuongTien::nhap();
            cout<<"Nhap dung tich xe: ";
            cin>>dungTich;
            cout<<"Nhap loai xe: ";
            getline(cin, loaiXe);
        }
};

int main(){
    PhuongTien** ds = NULL;
    int curVal = 0;
    int choice;
    do {
        cout << "\n========== MENU ==========" << endl;
        cout << "1. Nhap danh sach phuong tien" << endl;
        cout << "2. Xuat danh sach phuong tien" << endl;
        cout << "3. Tim phuong tien co gia ban cao nhat" << endl;
        cout << "4. Thoat" << endl;
        cout << "Nhap lua chon: ";
        cin>>choice;

        switch(choice) {
            case 1: {
                int newVal;
                cout<< "Nhap so luong phuong tien muon them: ";
                cin>> newVal;

                int sumVal = newVal + curVal;
                PhuongTien** newds = new PhuongTien*[sumVal];

                for (int i = 0; i < curVal; i++){
                    newds[i] = ds[i];
                }

                delete[] ds;
                ds = newds;

                for (int i = curVal; i < sumVal; i++){
                    int loai;
                    cout<< "Chon loai(1.Xe may , 2.Xe oto): ";
                    cin >> loai;
                    if(loai == 1){
                        ds[i] = new XeMay();
                    }
                    if(loai == 2){
                        ds[i] = new XeOto();
                    }
                    ds[i]->nhap();
                }

                curVal = sumVal;
                break;
            }
            case 2: {
                if (curVal == 0) {
                    cout << "Danh sach rong!" << endl;
                    break;
                }
                
                for (int i = 0; i < curVal; i++) {
                    ds[i]->xuat();
                }
                break;
            }

            case 3: {
                if (curVal == 0) {
                    cout << "Danh sach rong!" << endl;
                    break;
                }
                double maxGia = ds[0]->getGiaBan();
                for (int i = 1; i < curVal; i++) {
                    if (ds[i]->getGiaBan() > maxGia) {
                        maxGia = ds[i]->getGiaBan();
                    }
                }
                cout << "\n--- XE CO GIA CAO NHAT (" << maxGia << ") ---" << endl;
                for (int i = 0; i < curVal; i++) {
                    if (ds[i]->getGiaBan() == maxGia) {
                        ds[i]->xuat();
                    }
                }
                break;
            }
        }
    } while (choice != 4);

    for (int i = 0; i < curVal; i++) {
        delete ds[i];
    }
    delete[] ds;
    ds = NULL;
    
    return 0;
}