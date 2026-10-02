#include "Date.h"
#include <iomanip>

using namespace std;

Date::Date(int d, int m, int y) : day(d), month(m), year(y){}

int Date::dateinmonth(int m, int y) const {
    switch (m) {
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return 28;
        default:
            return 31;
    }
}

Date& Date::operator++() {
    day++;
    if (day > dateinmonth(month, year)) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
    return *this;
}

Date& Date::operator--(){
    day--;
    if (day < 1) {
        month--;
        if (month < 1) {
            month = 12;
            year--;
        }
        day = dateinmonth(month, year);
    }
    return *this;
}

ostream& operator<<(ostream& os, const Date& dt) {
    os << dt.day << "/" << dt.month << "/" << dt.year;
    return os;
}

istream& operator>>(istream& is, Date& dt) {
    char sep1, sep2;
    if (is >> dt.day >> dt.month >> dt.year) {}
    return is;
}