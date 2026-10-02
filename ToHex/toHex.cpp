#include <iostream>
#include "Stack.h"
using namespace std;
int main(){
    int n;
    cout<<"Nhập số nguyên n:";
    cin>>n;
    Stack S(8);
    do {
        S.Push(n%16);
        n = n / 16;
    } while (n);
    cout<<"Dãy số thập lục phân:";
    int x;
    char hex[] = "0123456789ABCDEF";
    while (!S.isEmpty()) {
        S.Pop(x);
        cout<<hex[x];
    }    
    cout<<endl;
}