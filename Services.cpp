#include "Services.h"

UserService::UserService() {}

UserService::~UserService() {
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];
    }
}

void UserService::addUser(User* user) {
    if (user != NULL) {
        users.push_back(user);
    }
}

User* UserService::authenticate(const string& email, const string& password) {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->login(email, password)) {
            return users[i];
        }
    }
    return NULL;
}

User* UserService::findById(const string& userId) const {
    for (int i = 0; i < (int)users.size(); i++) {
        if (users[i]->getUserId() == userId) {
            return users[i];
        }
    }
    return NULL;
}

bool UserService::vehicleExists(const string& vehicleId) const {
    for (int i = 0; i < (int)users.size(); i++) {
        CampusMember* member = dynamic_cast<CampusMember*>(users[i]);
        if (member != NULL && member->hasVehicle(vehicleId)) {
            return true;
        }
    }
    return false;
}

bool UserService::plateExists(const string& plate) const {
    for (int i = 0; i < (int)users.size(); i++) {
        CampusMember* member = dynamic_cast<CampusMember*>(users[i]);
        if (member != NULL && member->hasPlate(plate)) {
            return true;
        }
    }
    return false;
}

bool UserService::isStaffVehicle(const string& vehicleId) const {
    for (int i = 0; i < (int)users.size(); i++) {
        Staff* staff = dynamic_cast<Staff*>(users[i]);
        if (staff != NULL && staff->hasVehicle(vehicleId)) {
            return true;
        }
    }
    return false;
}

const vector<User*>& UserService::getAllUsers() const { return users; }

void UserService::clear() {
    for (int i = 0; i < (int)users.size(); i++) {
        delete users[i];
    }
    users.clear();
}

PermitService::PermitService() { nextPassId = 1; }

bool PermitService::hasActiveOrPendingPermit(const string& vehicleId) const {
    for (int i = 0; i < (int)permits.size(); i++) {
        if (permits[i].getVehicleId() == vehicleId &&
            (permits[i].getStatus() == PERMIT_PENDING ||
             permits[i].isValid(DateUtil::today()))) {
            return true;
        }
    }
    return false;
}

string PermitService::submitPermit(const CampusMember& member, const string& vehicleId) {
    if (!member.hasVehicle(vehicleId) || hasActiveOrPendingPermit(vehicleId)) {
        return "";
    }
    ParkingPermit permit = member.requestPermit(vehicleId);
    permits.push_back(permit);
    return permit.getPermitId();
}

int PermitService::findPermitIndex(const string& permitId) const {
    for (int i = 0; i < (int)permits.size(); i++) {
        if (permits[i].getPermitId() == permitId) {
            return i;
        }
    }
    return -1;
}

int PermitService::findPassIndex(const string& passId) const {
    for (int i = 0; i < (int)visitorPasses.size(); i++) {
        if (visitorPasses[i].getPassId() == passId) {
            return i;
        }
    }
    return -1;
}

bool PermitService::approvePermit(const Administrator& admin, const string& permitId) {
    int idx = findPermitIndex(permitId);
    if (idx < 0) {
        return false;
    }
    return admin.approvePermit(permits[idx]);
}

bool PermitService::revokePermit(const Administrator& admin, const string& permitId,
                                 const string& reason) {
    int idx = findPermitIndex(permitId);
    if (idx < 0) {
        return false;
    }
    return admin.revokePermit(permits[idx], reason);
}

string PermitService::issueVisitorPass(const Administrator& admin,
                                       const string& visitorName,
                                       const string& plate,
                                       const string& validUntil) {
    string id = "VP-" + to_string(nextPassId);
    VisitorPass pass = admin.issueVisitorPass(id, visitorName, plate, validUntil);
    if (pass.getStatus() != PASS_ACTIVE) {
        return "";
    }
    nextPassId++;
    visitorPasses.push_back(pass);
    return id;
}

vector<ParkingPermit>& PermitService::getPermits() { return permits; }
const vector<ParkingPermit>& PermitService::getPermits() const { return permits; }
const vector<VisitorPass>& PermitService::getVisitorPasses() const { return visitorPasses; }
vector<VisitorPass>& PermitService::getVisitorPasses() { return visitorPasses; }

void PermitService::addPermit(const ParkingPermit& permit) { permits.push_back(permit); }
void PermitService::addVisitorPass(const VisitorPass& pass) { visitorPasses.push_back(pass); }
void PermitService::setNextPassId(int value) { nextPassId = (value > 0) ? value : 1; }

void PermitService::clearAll() {
    permits.clear();
    visitorPasses.clear();
    nextPassId = 1;
}

GateService::GateService() {
    spaces.push_back(ParkingSpace("SP-101", "202", "Regular"));
    spaces.push_back(ParkingSpace("SP-102", "202", "Regular"));
    spaces.push_back(ParkingSpace("SP-201", "101", "Reserved"));
    spaces.push_back(ParkingSpace("SP-301", "303", "Visitor"));
}

string GateService::verifyAndAssignForPermit(const SecurityOfficer& officer,
                                             ParkingPermit& permit,
                                             bool isStaffMember) {
    if (!officer.verifyPermit(permit)) {
        return "";
    }
    if (permit.getSpaceId() != "") {
        return permit.getSpaceId();
    }
    string allowedType = isStaffMember ? "Reserved" : "Regular";
    for (int i = 0; i < (int)spaces.size(); i++) {
        if (spaces[i].checkAvailability() && spaces[i].getSpaceType() == allowedType) {
            spaces[i].markOccupied();
            permit.assignSpace(spaces[i].getSpaceId());
            return spaces[i].getSpaceId();
        }
    }
    return "";
}

string GateService::verifyAndAssignForVisitor(const SecurityOfficer& officer,
                                              VisitorPass& pass) {
    if (!officer.verifyVisitorPass(pass)) {
        return "";
    }
    if (pass.getSpaceId() != "") {
        return pass.getSpaceId();
    }
    for (int i = 0; i < (int)spaces.size(); i++) {
        if (spaces[i].checkAvailability() && spaces[i].getSpaceType() == "Visitor") {
            spaces[i].markOccupied();
            pass.assignSpace(spaces[i].getSpaceId());
            return spaces[i].getSpaceId();
        }
    }
    return "";
}

string GateService::releaseVisitorSpace(VisitorPass& pass) {
    string released = pass.releaseSpace();
    for (int i = 0; i < (int)spaces.size(); i++) {
        if (spaces[i].getSpaceId() == released) {
            spaces[i].markAvailable();
        }
    }
    return released;
}

string GateService::releasePermitSpace(ParkingPermit& permit) {
    string released = permit.releaseSpace();
    for (int i = 0; i < (int)spaces.size(); i++) {
        if (spaces[i].getSpaceId() == released) {
            spaces[i].markAvailable();
        }
    }
    return released;
}

const vector<ParkingSpace>& GateService::getSpaces() const { return spaces; }

void GateService::replaceSpaces(const vector<ParkingSpace>& newSpaces) {
    spaces = newSpaces;
}

EnforcementService::EnforcementService() { nextPaymentId = 1; }

void EnforcementService::resolveViolation(const string& violationId) {
    for (int i = 0; i < (int)violations.size(); i++) {
        if (violations[i].getViolationId() == violationId) {
            violations[i].resolve();
        }
    }
}

string EnforcementService::issueViolationWithFine(const SecurityOfficer& officer,
                                                  const string& vehicleId,
                                                  const string& reason,
                                                  double fineAmount) {
    if (fineAmount <= 0) {
        return "";
    }
    Violation violation = officer.recordViolation(vehicleId, reason);
    if (!violation.record()) {
        return "";
    }
    Fine fine = violation.createFine(fineAmount);
    violations.push_back(violation);
    fines.push_back(fine);
    return fine.getFineId();
}

vector<Fine> EnforcementService::getUnpaidFinesForMember(
    const CampusMember& member) const {
    vector<Fine> mine;
    for (int i = 0; i < (int)fines.size(); i++) {
        if (fines[i].getStatus() == FINE_UNPAID &&
            member.hasVehicle(fines[i].getVehicleId())) {
            mine.push_back(fines[i]);
        }
    }
    return mine;
}

bool EnforcementService::payMemberFine(const CampusMember& member,
                                       const string& fineId,
                                       const IPaymentProcessor& processor,
                                       string& receiptOut) {
    for (int i = 0; i < (int)fines.size(); i++) {
        if (fines[i].getFineId() == fineId &&
            member.hasVehicle(fines[i].getVehicleId())) {
            Payment payment("PAY-" + to_string(nextPaymentId), fines[i].getAmount(),
                            DateUtil::today(), processor.getMethodName(), fineId);
            if (payment.process(&processor) && fines[i].pay()) {
                nextPaymentId++;
                payments.push_back(payment);
                resolveViolation(fines[i].getViolationId());
                receiptOut = payment.generateReceipt();
                return true;
            }
            return false;
        }
    }
    return false;
}

bool EnforcementService::waiveFine(const string& fineId, const string& reason) {
    for (int i = 0; i < (int)fines.size(); i++) {
        if (fines[i].getFineId() == fineId && fines[i].getStatus() == FINE_UNPAID) {
            fines[i].waive(reason);
            if (fines[i].getStatus() == FINE_WAIVED) {
                resolveViolation(fines[i].getViolationId());
                return true;
            }
        }
    }
    return false;
}

bool EnforcementService::refundPayment(const string& paymentId) {
    for (int i = 0; i < (int)payments.size(); i++) {
        if (payments[i].getPaymentId() == paymentId) {
            return payments[i].refund();
        }
    }
    return false;
}

const vector<Fine>& EnforcementService::getAllFines() const { return fines; }
const vector<Payment>& EnforcementService::getAllPayments() const { return payments; }
const vector<Violation>& EnforcementService::getAllViolations() const { return violations; }

void EnforcementService::addViolation(const Violation& violation) { violations.push_back(violation); }
void EnforcementService::addFine(const Fine& fine) { fines.push_back(fine); }
void EnforcementService::addPayment(const Payment& payment) { payments.push_back(payment); }
void EnforcementService::setNextPaymentId(int value) { nextPaymentId = (value > 0) ? value : 1; }

void EnforcementService::clearAll() {
    violations.clear();
    fines.clear();
    payments.clear();
    nextPaymentId = 1;
}
