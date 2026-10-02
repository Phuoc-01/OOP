#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H
#include <iostream>
using namespace std;

class Polynomial {
    private:
        int n;
        double* a;
    public:
        Polynomial();
        Polynomial(int size);
        Polynomial(const Polynomial& p);
        ~Polynomial();

        Polynomial operator+ (const Polynomial& p)const;
        Polynomial operator- (const Polynomial& p) const;
        friend istream& operator>> (istream& inp, Polynomial& p);
        friend ostream& operator<< (ostream& out, const Polynomial& p);

        Polynomial& operator= (const Polynomial& p1);
        double& operator[] (int index);
        double operator() (double x) const;
};

#endif