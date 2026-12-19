#include "DomainTypes.h"
#include <cstdio>
#include <ctime>

string DateUtil::dateText(int yearsAhead) {
    time_t now = time(NULL);
    tm* t = localtime(&now);
    t->tm_year += yearsAhead;
    mktime(t);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", t);
    return string(buffer);
}

bool DateUtil::isValidDate(const string& date) {
    int year = 0, month = 0, day = 0;
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }
    if (sscanf(date.c_str(), "%4d-%2d-%2d", &year, &month, &day) != 3) {
        return false;
    }
    tm t = tm();
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    t.tm_hour = 12;
    if (mktime(&t) == (time_t)-1) {
        return false;
    }
    return t.tm_year == year - 1900 && t.tm_mon == month - 1 && t.tm_mday == day;
}

string DateUtil::today() { return dateText(0); }
string DateUtil::nextYear() { return dateText(1); }
