#include "Polynomial.h"
#include <cmath>

using namespace std;

Polynomial::Polynomial(): n(0){
    a = new double [1];
    a[0] = 0.0;
}

Polynomial::Polynomial(int size) : n(size){
    if (n < 0) n = 0;
    a = new double [n + 1];
    for (int i = 0; i<=n; i++){
        a[i] = 0.0;
    }
}

Polynomial::Polynomial(const Polynomial& p) : n(p.n){
    a = new double [n+1];
    for (int i =0; i<=n; i++){
        a[i] = p.a[i];
    }
}

Polynomial::~Polynomial(){
    delete [] a;
    a = NULL;
}

Polynomial Polynomial::operator+ (const Polynomial& p)const{
    int maxD = (n > p.n)? n : p.n;
    Polynomial res(maxD);

    for (int i = 0; i <= maxD; ++i){
        double v1 = (i<=n)?a[i]:0.0;
        double v2 = (i<=p.n)?p.a[i]:0.0;
        res.a[i] = v1 + v2;
    }
    return res;
}

Polynomial Polynomial::operator- (const Polynomial& p) const{
    int maxD = (n>p.n)?n:p.n;
    Polynomial res(maxD);
    for (int i =0; i<=maxD; i++){
        double v1 = (i<=n)?a[i]:0.0;
        double v2 = (i<=p.n)?p.a[i]:0.0;
        res.a[i] = v1 - v2;
    }
    return res;
}

istream& operator>> (istream& inp, Polynomial& p){
    cout<<"Nhap bac cua da thuc: ";
    inp>>p.n;
    if (p.n < 0) p.n = 0;

    delete [] p.a;
    p.a = new double [p.n + 1];
    for (int i = p.n ; i>=0; --i){
        inp>>p.a[i];
    }
    return inp;
}


ostream& operator<< (ostream& out, const Polynomial& p){
    bool isF = true;
    for (int i = p.n; i>=0; --i){
        if (p.a[i] == 0) continue;

        if (!isF && p.a[i]>0){
            out<< " + ";
        }
        if (p.a[i] < 0) out << " - ";
        
        double signfix = abs(p.a[i]);

        if (i == 0 || signfix != 1.0){
            out<<signfix;
        }

        if (i > 0){
            out << "x";
            if (i > 1){
                out<<"^"<<i;
            }
        }
        isF = false;
    }
    if (isF) out<<"0";
    return out;
}

Polynomial& Polynomial::operator= (const Polynomial& p){
    if (this != &p){
        delete [] a;
        n = p.n;
        a = new double [p.n + 1];
        for (int i = 0; i <= n; ++i){
            a[i] = p.a[i];
        }
    }
    return *this;
}

double& Polynomial::operator[] (int index){
    if (index < 0 || index > n){
        throw out_of_range("vuot qua da thuc");
    }
    return a[index];
}

double Polynomial::operator() (double x) const{
    double res = 0;
    for (int i = 0; i<=n; i++){
        res += a[i] * pow(x,i);
    }
    return res;
}