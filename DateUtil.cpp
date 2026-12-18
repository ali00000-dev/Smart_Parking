#include "DomainTypes.h"
#include <ctime>

string DateUtil::dateText(int yearsAhead) {
    time_t now = time(NULL);
    tm* t = localtime(&now);
    t->tm_year += yearsAhead;
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", t);
    return string(buffer);
}

string DateUtil::today() { return dateText(0); }
string DateUtil::nextYear() { return dateText(1); }
