#include "List.h"
#include <iostream>
using namespace std;
List::List(){
    head = nullptr;
}
List::List(const List& p){
    if (p.head == NULL) {
        head = NULL;
        return;
    } else {
        head = new node;
        head->data = p.head->data;
        node* curr = head;
        node* pCurr = p.head->next;
        while (pCurr != NULL) {
            curr->next = new node;
            curr = curr->next;
            curr->data = pCurr->data;
            pCurr = pCurr->next;
        }
        curr->next = NULL;
    }
}
List::~List(){
    while (head != NULL) {
        node* tmp = head;
        head = head->next;
        delete tmp;
    }
}
void List::insertTop(int value){
    node* p = new node;
    p->data = value;
    p->next = head;
    head = p;
}
void List::insertLast(int value){
    node* p = new node;
    p->data = value;
    p->next = NULL;
    if (head == NULL) {
        head = p;
    } else {
        node* q = head;
        while (q->next != NULL) q = q -> next;
        q->next = p;
    }
}
void List::insertAfter(int value, int valinsert){
    node* p = new node;
    p->data = valinsert;
    if (head == NULL) {
        head = p;
        p->next = NULL;
    } else {
        node* q = head;
        while (q != NULL && q->data != value) q = q->next;
        if (q != NULL){
            p->next = q->next;
            q->next = p;
        }
    }
}
void List::deleteTop(){
    if (head != NULL) {
        node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void List::deleteLast(){
    if (head == NULL) return;
    node* p = new node;
    p = head;
    while (p->next->next != NULL) {
        p = p->next;
    }
    node* tmp = p->next;
    p->next = NULL;
    delete tmp;
}

void List::deleteAt(int position){
    int cnt = 0;
    node* p = new node;
    p = head;
    if (position == 0) {
        head = head->next;
        delete p;
        return;
    }
    while (p != NULL && cnt < position - 1) {
        p = p->next;
        cnt++;
    }
    if (p->next != NULL) {
        node* tmp = p->next;
        p->next = p->next->next;
        delete tmp;
    }
}

bool ascending(int a, int b) {
    return a > b; 
}

bool descending(int a, int b) {
    return a < b;
}
void List::sort(bool (*cmp)(int, int)){
    for (node* p = head; p != NULL; p = p->next) {
        for (node* q = p->next; q != NULL; q = q->next) {
            if (cmp(p->data, q->data)) {
                int tmp = p->data;
                p->data = q->data;
                q->data = tmp;
            }
        }
    }
}
bool List::find(int value){
    node* p = new node;
    p = head;
    while (p != NULL) {
        if (p->data == value) return true;
        p = p->next;
    }
    return false;
}
void List::display(){
    node* p = new node;
    p = head;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << std::endl;
}
int List::getValue(int pos){
    int cnt = 0;
    node* p = new node;
    p = head;
    while (p != NULL && cnt != pos) p = p->next;
    int res = p->data;
    return res;
}