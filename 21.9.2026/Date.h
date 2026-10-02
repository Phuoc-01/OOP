#ifndef DATE_H
#define DATE_H
#include <iostream>
using namespace std;
class Date{
    private:
        int day;
        int month;
        int year;
    public:
        Date(int d = 1, int m = 1, int y = 2026);
        int dateinmonth(int m, int y) const;
        Date& operator ++();
        Date& operator --();
        friend ostream& operator<<(ostream& os, const Date& dt);
        friend istream& operator>>(istream& is, Date& dt);
};

#endif