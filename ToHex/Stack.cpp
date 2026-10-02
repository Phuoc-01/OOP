#include "Stack.h"
Stack::Stack(int sz){
    size = sz;
    data = new int [sz];
    top = -1;
}
Stack::~Stack(){
    delete [] data;
}
void Stack::Push(int x){
    if (!isFull())
        data[++top] = x;
}
void Stack::Pop(int &x){
    if (!isEmpty())
        x = data[top--];
}
bool Stack::isFull(){
    return (top == size-1);
}
bool Stack::isEmpty(){
    return (top == -1);
}