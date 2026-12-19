#ifndef DOMAIN_TYPES_H
#define DOMAIN_TYPES_H

#include <string>
using namespace std;

enum PermitStatus { PERMIT_PENDING, PERMIT_APPROVED, PERMIT_REVOKED, PERMIT_EXPIRED };
enum SpaceStatus { SPACE_AVAILABLE, SPACE_OCCUPIED };
enum PassStatus { PASS_ACTIVE, PASS_REVOKED, PASS_EXPIRED };
enum ViolationStatus { VIOLATION_OPEN, VIOLATION_RESOLVED };
enum FineStatus { FINE_UNPAID, FINE_PAID, FINE_WAIVED };
enum PaymentStatus { PAYMENT_COMPLETED, PAYMENT_REFUNDED };

const int MAX_VEHICLES = 3;

class DateUtil {
private:
    static string dateText(int yearsAhead);

public:
    static string today();
    static string nextYear();
    static bool isValidDate(const string& date);
};

#endif
