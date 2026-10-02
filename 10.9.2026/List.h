#ifndef List_H
#define List_H
#include <iostream>

struct node{
    int data;
    node* next;
};

typedef struct node* listnode;
class List{
    private:
        listnode head;
    public:
        List();
        List(const List& p);
        ~List();
        void insertTop(int value);
        void insertLast(int value);
        void insertAfter(int value, int Valinsert);
        
        void deleteTop();
        void deleteLast();
        void deleteAt(int position);
        
        void sort(bool (*cmp)(int, int));
        
        int getValue(int position);
        bool find(int value);
        
        void display();
};

bool ascending(int a, int b);
bool descending(int a, int b);

#endif