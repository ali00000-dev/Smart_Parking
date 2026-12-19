#ifndef SERVICES_H
#define SERVICES_H

#include "Models.h"

class UserService {
private:
    vector<User*> users;

public:
    UserService();
    ~UserService();
    UserService(const UserService&) = delete;
    UserService& operator=(const UserService&) = delete;

    void addUser(User* user);
    User* authenticate(const string& email, const string& password);
    User* findById(const string& userId) const;
    bool vehicleExists(const string& vehicleId) const;
    bool plateExists(const string& plate) const;
    bool isStaffVehicle(const string& vehicleId) const;
    const vector<User*>& getAllUsers() const;
    void clear();
};

class PermitService {
private:
    vector<ParkingPermit> permits;
    vector<VisitorPass> visitorPasses;
    int nextPassId;

public:
    PermitService();
    bool hasActiveOrPendingPermit(const string& vehicleId) const;
    string submitPermit(const CampusMember& member, const string& vehicleId);
    bool approvePermit(const Administrator& admin, const string& permitId);
    bool revokePermit(const Administrator& admin, const string& permitId, const string& reason);
    string issueVisitorPass(const Administrator& admin, const string& visitorName,
                            const string& plate, const string& validUntil);
    int findPermitIndex(const string& permitId) const;
    int findPassIndex(const string& passId) const;
    vector<ParkingPermit>& getPermits();
    const vector<ParkingPermit>& getPermits() const;
    const vector<VisitorPass>& getVisitorPasses() const;
    vector<VisitorPass>& getVisitorPasses();
    void addPermit(const ParkingPermit& permit);
    void addVisitorPass(const VisitorPass& pass);
    void setNextPassId(int value);
    void clearAll();
};

class GateService {
private:
    vector<ParkingSpace> spaces;

public:
    GateService();
    string verifyAndAssignForPermit(const SecurityOfficer& officer, ParkingPermit& permit,
                                    bool isStaffMember);
    string verifyAndAssignForVisitor(const SecurityOfficer& officer, VisitorPass& pass);
    string releaseVisitorSpace(VisitorPass& pass);
    string releasePermitSpace(ParkingPermit& permit);
    const vector<ParkingSpace>& getSpaces() const;
    void replaceSpaces(const vector<ParkingSpace>& newSpaces);
};

class EnforcementService {
private:
    vector<Violation> violations;
    vector<Fine> fines;
    vector<Payment> payments;
    int nextPaymentId;

    void resolveViolation(const string& violationId);

public:
    EnforcementService();
    string issueViolationWithFine(const SecurityOfficer& officer, const string& vehicleId,
                                  const string& reason, double fineAmount);
    vector<Fine> getUnpaidFinesForMember(const CampusMember& member) const;
    bool payMemberFine(const CampusMember& member, const string& fineId,
                       const IPaymentProcessor& processor, string& receiptOut);
    bool waiveFine(const string& fineId, const string& reason);
    bool refundPayment(const string& paymentId);
    const vector<Fine>& getAllFines() const;
    const vector<Payment>& getAllPayments() const;
    const vector<Violation>& getAllViolations() const;
    void addViolation(const Violation& violation);
    void addFine(const Fine& fine);
    void addPayment(const Payment& payment);
    void setNextPaymentId(int value);
    void clearAll();
};

#endif
