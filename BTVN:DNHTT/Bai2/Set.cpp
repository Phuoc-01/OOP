#include "Set.h"
#include <iostream>
using namespace std;


Set::Set(int MaxSize) : n(0), size(MaxSize>0?MaxSize:100){
    data = new int [size];
}

Set::Set(const int* a, int a_size): n(0), size(a_size>0?a_size:100){
    if (a_size > size) size = a_size;

    data = new int [size];
    for (int i=0; i<a_size; i++){
        if (n > size) break;
        bool exist = false;
        for (int j = 0; j<n; j++){
            if (data[i] == a[i]){
                exist = true;
                break;
            }
        }
        if (!exist){
            data[n++] = a[i];
        }
    }
}

Set::Set(const Set& p): n(p.n), size(p.size){
    data = new int [size]; 
    for (int i = 0; i<size; i++){
        data[i] = p.data[i];
    }
}
Set::~Set(){
    delete [] data;
    data = NULL;
}

Set& Set::operator= (const Set& p){
    if (this != &p){
        delete [] data;
        data = new int[size];
        n = p.n;
        size = p.size;
        for (int i=0; i<n; i++){
            data[i] = p.data[i];
        }
    }
    return *this;
}

Set Set::operator+ (int val) const{
    Set res(*this);

    for (int i = 0; i<n; i++){
        if (data[i] == val) return res; 
    }

    if (res.n >= res.size){
        cout<<"day bo nho, khong the them"<<endl;
        return res;
    }

    res.data[res.n++] = val;
    return res;
}

Set Set::operator- (int val) const{
    Set res(*this);
    for (int i = 0; i<res.n; i++){
        if (res.data[i] ==  val){
            for (int j = i; j < res.n-1; j++){
                res.data[i] = res.data[i+1];
            }
            res.n--;
            break;
        }
    }
    return res;
}

Set Set::operator+(const Set& p) const{
    Set res(size + p.size);
    for (int i = 0; i<n; i++){
        res = res + data[i];
    }

    for (int i = 0; i<p.n; i++){
        res = res + p.data[i];
    }
    return res;
}

Set Set::operator-(const Set& p) const{
    Set res(size);
    for (int i = 0; i<n; i++){
        if(!p(data[i])){
            res = res + data[i];
        }
    }
    return res;
}

Set Set::operator*(const Set& p) const{
    int maxS = size < p.size ? size : p.size;
    Set res(maxS);
    for (int i = 0; i<n; i++){
        if (p(data[i])){
            res = res + data[i];
        }
    }
    return res;
}

bool Set::operator()(int val) const {
    for (int i = 0; i < n; ++i) {
        if (data[i] == val) return true;
    }
    return false;
}

int& Set::operator[](int index) {
    if (index < 0 || index >= n) {
        throw out_of_range("Chi so vuot qua kich thuoc tap hop");
    }
    return data[index];
}       

ostream& operator<<(ostream& out, const Set& p){
    out << "{ ";
    for (int i = 0; i < p.n; ++i) {
        out << p.data[i];
        if (i < p.n - 1) out << ", ";
    }
    out << " }";
    return out;
}