#ifndef SET_H
#define SET_H
#include <iostream>
using namespace std;

class Set{
    private:
        int n;
        int* data;
        int size;
    public:
        Set(int MaxSize = 100);
        Set(const int* a, int a_size);
        Set(const Set& p);
        ~Set();

        Set& operator= (const Set& p);
        Set operator+ (int val) const;
        Set operator- (int val) const;

        Set operator+(const Set& p) const;
        Set operator-(const Set& p) const;
        Set operator*(const Set& p) const;

        bool operator() (int val) const;
        int& operator[] (int index);
        
        friend ostream& operator<<(ostream& out, const Set& p);
};


#endif