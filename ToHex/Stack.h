#ifndef Stack_h
#define Stack_h
class Stack {
    private:
        int size;
        int *data;
        int top;
    public:
        Stack(int sz = 10);
        ~Stack();
        void Push(int x);
        void Pop(int &x);
        bool isFull();
        bool isEmpty();
};
#endif