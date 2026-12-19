#include "Models.h"
#include <functional>
#include <iomanip>
#include <sstream>

string CardPaymentProcessor::getMethodName() const { return "Card"; }
bool CardPaymentProcessor::authorize(double amount) const { return amount > 0; }

string CashPaymentProcessor::getMethodName() const { return "Cash"; }
bool CashPaymentProcessor::authorize(double amount) const { return amount > 0; }

string WalletPaymentProcessor::getMethodName() const { return "Mobile Wallet"; }
bool WalletPaymentProcessor::authorize(double amount) const { return amount > 0; }

Vehicle::Vehicle(const string& id, const string& plate, const string& vehicleMake,
                 const string& vehicleModel) {
    vehicleId = id;
    plateNumber = plate;
    make = vehicleMake;
    model = vehicleModel;
}

bool Vehicle::updateDetails(const string& newMake, const string& newModel) {
    if (newMake == "" || newModel == "") {
        return false;
    }
    make = newMake;
    model = newModel;
    return true;
}

string Vehicle::getPlateNumber() const { return plateNumber; }
string Vehicle::getVehicleId() const { return vehicleId; }
string Vehicle::getMake() const { return make; }
string Vehicle::getModel() const { return model; }

User::User(const string& id, const string& userName, const string& userEmail,
           const string& password) {
    userId = id;
    name = userName;
    email = userEmail;
    passwordHash = hashPassword(password);
    loggedIn = false;
    active = true;
}

string User::hashPassword(const string& password) {
    return to_string(hash<string>()("campus-salt" + password));
}

bool User::login(const string& inputEmail, const string& password) {
    if (!active) {
        return false;
    }
    if (email == inputEmail && passwordHash == hashPassword(password)) {
        loggedIn = true;
        return true;
    }
    return false;
}

void User::logout() { loggedIn = false; }
string User::getUserId() const { return userId; }
string User::getName() const { return name; }
string User::getEmail() const { return email; }
string User::getPasswordHash() const { return passwordHash; }
void User::setPasswordHash(const string& hash) { passwordHash = hash; }
bool User::isLoggedIn() const { return loggedIn; }
bool User::isActive() const { return active; }
void User::setActive(bool status) { active = status; }

CampusMember::CampusMember(const string& userId, const string& name, const string& email,
                           const string& password, const string& dept)
    : User(userId, name, email, password) {
    department = dept;
}

bool CampusMember::addVehicle(const Vehicle& vehicle) {
    if ((int)vehicles.size() >= MAX_VEHICLES) {
        return false;
    }
    vehicles.push_back(vehicle);
    return true;
}

bool CampusMember::hasVehicle(const string& id) const {
    for (int i = 0; i < (int)vehicles.size(); i++) {
        if (vehicles[i].getVehicleId() == id) {
            return true;
        }
    }
    return false;
}

bool CampusMember::hasPlate(const string& plateNumber) const {
    for (int i = 0; i < (int)vehicles.size(); i++) {
        if (vehicles[i].getPlateNumber() == plateNumber) {
            return true;
        }
    }
    return false;
}

int CampusMember::vehicleCount() const { return (int)vehicles.size(); }
string CampusMember::getDepartment() const { return department; }
const vector<Vehicle>& CampusMember::getVehicles() const { return vehicles; }

ParkingPermit CampusMember::requestPermit(const string& vehicleId) const {
    if (!hasVehicle(vehicleId)) {
        return ParkingPermit("", "", DateUtil::today(), DateUtil::today());
    }
    return ParkingPermit(ParkingPermit::newId(), vehicleId,
                         DateUtil::today(), DateUtil::nextYear());
}

vector<ParkingSpace> CampusMember::viewAvailableSpaces(
    const vector<ParkingSpace>& allSpaces) const {
    vector<ParkingSpace> available;
    for (int i = 0; i < (int)allSpaces.size(); i++) {
        if (allSpaces[i].checkAvailability()) {
            available.push_back(allSpaces[i]);
        }
    }
    return available;
}

bool CampusMember::canAccessMenu(int choice) const {
    return choice == 1 || choice == 2 || choice == 3 || choice == 5 || choice == 8;
}

Student::Student(const string& userId, const string& name, const string& email,
                 const string& password, const string& id, const string& dept)
    : CampusMember(userId, name, email, password, dept) {
    studentId = id;
}

void Student::logout() { User::logout(); }
string Student::getRoleName() const { return "Student"; }
string Student::getStudentId() const { return studentId; }

Staff::Staff(const string& userId, const string& name, const string& email,
             const string& password, const string& id, const string& dept)
    : CampusMember(userId, name, email, password, dept) {
    employeeId = id;
}

void Staff::logout() { User::logout(); }
string Staff::getRoleName() const { return "Staff"; }
string Staff::getEmployeeId() const { return employeeId; }

SecurityOfficer::SecurityOfficer(const string& userId, const string& name,
                                 const string& email, const string& password,
                                 const string& id)
    : User(userId, name, email, password) {
    officerId = id;
}

bool SecurityOfficer::verifyPermit(const ParkingPermit& permit) const {
    return permit.isValid(DateUtil::today());
}

bool SecurityOfficer::verifyVisitorPass(const VisitorPass& pass) const {
    return pass.isValid(DateUtil::today());
}

Violation SecurityOfficer::recordViolation(const string& vehicleId,
                                           const string& reason) const {
    return Violation(Violation::newId(), vehicleId, DateUtil::today(), reason);
}

void SecurityOfficer::logout() { User::logout(); }
string SecurityOfficer::getRoleName() const { return "Security Officer"; }
string SecurityOfficer::getOfficerId() const { return officerId; }

bool SecurityOfficer::canAccessMenu(int choice) const {
    return choice == 1 || choice == 5 || choice == 6 || choice == 7 || choice == 10;
}

Administrator::Administrator(const string& userId, const string& name,
                             const string& email, const string& password,
                             const string& id)
    : User(userId, name, email, password) {
    adminId = id;
}

bool Administrator::approvePermit(ParkingPermit& permit) const {
    if (!permit.submit() || permit.getStatus() != PERMIT_PENDING) {
        return false;
    }
    permit.approve();
    return true;
}

bool Administrator::revokePermit(ParkingPermit& permit, const string& reason) const {
    if (reason == "" || permit.getStatus() == PERMIT_REVOKED ||
        permit.getStatus() == PERMIT_EXPIRED) {
        return false;
    }
    permit.revoke(reason);
    return true;
}

bool Administrator::manageUser(User& targetUser, bool activeStatus) const {
    if (targetUser.getUserId() == getUserId()) {
        return false;
    }
    targetUser.setActive(activeStatus);
    return true;
}

VisitorPass Administrator::issueVisitorPass(const string& passId, const string& visitorName,
                                            const string& plate,
                                            const string& validUntil) const {
    VisitorPass pass(passId, visitorName, plate, validUntil);
    pass.issue();
    return pass;
}

void Administrator::logout() { User::logout(); }
string Administrator::getRoleName() const { return "Administrator"; }
string Administrator::getAdminId() const { return adminId; }

bool Administrator::canAccessMenu(int choice) const {
    return choice == 1 || choice == 4 || choice == 5 || choice == 9 ||
           choice == 11 || choice == 12;
}

int ParkingPermit::nextId = 1;

string ParkingPermit::newId() {
    string id = "PRM-" + to_string(nextId);
    nextId++;
    return id;
}

void ParkingPermit::setNextId(int value) {
    nextId = (value > 0) ? value : 1;
}

ParkingPermit::ParkingPermit(const string& id, const string& linkedVehicleId,
                             const string& issued, const string& expires) {
    permitId = id;
    vehicleId = linkedVehicleId;
    issueDate = issued;
    expiryDate = expires;
    status = PERMIT_PENDING;
    spaceId = "";
    revokeReason = "";
}

bool ParkingPermit::submit() const {
    return vehicleId != "" && status == PERMIT_PENDING;
}

void ParkingPermit::approve() {
    if (status == PERMIT_PENDING) {
        status = PERMIT_APPROVED;
    }
}

void ParkingPermit::revoke(const string& reason) {
    if (reason != "") {
        status = PERMIT_REVOKED;
        revokeReason = reason;
    }
}

bool ParkingPermit::isValid(const string& date) const {
    return status == PERMIT_APPROVED && date >= issueDate && date <= expiryDate;
}

string ParkingPermit::getPermitId() const { return permitId; }
string ParkingPermit::getVehicleId() const { return vehicleId; }
string ParkingPermit::getIssueDate() const { return issueDate; }
string ParkingPermit::getExpiryDate() const { return expiryDate; }
string ParkingPermit::getSpaceId() const { return spaceId; }
string ParkingPermit::getRevokeReason() const { return revokeReason; }
PermitStatus ParkingPermit::getStatus() const { return status; }

void ParkingPermit::restoreState(PermitStatus newStatus,
                                 const string& assignedSpaceId,
                                 const string& reason) {
    status = newStatus;
    spaceId = assignedSpaceId;
    revokeReason = reason;
}

void ParkingPermit::assignSpace(const string& id) {
    if (id != "") {
        spaceId = id;
    }
}

string ParkingPermit::releaseSpace() {
    string released = spaceId;
    spaceId = "";
    return released;
}

ParkingSpace::ParkingSpace(const string& id, const string& spaceZone,
                           const string& type, SpaceStatus initialStatus) {
    spaceId = id;
    zone = spaceZone;
    spaceType = type;
    status = initialStatus;
}

void ParkingSpace::markOccupied() { status = SPACE_OCCUPIED; }
void ParkingSpace::markAvailable() { status = SPACE_AVAILABLE; }
bool ParkingSpace::checkAvailability() const { return status == SPACE_AVAILABLE; }
string ParkingSpace::getSpaceId() const { return spaceId; }
string ParkingSpace::getZone() const { return zone; }
string ParkingSpace::getSpaceType() const { return spaceType; }

VisitorPass::VisitorPass(const string& id, const string& name, const string& plate,
                         const string& expiry) {
    passId = id;
    visitorName = name;
    vehiclePlate = plate;
    validUntil = expiry;
    status = PASS_ACTIVE;
    spaceId = "";
}

bool VisitorPass::issue() {
    if (passId == "" || visitorName == "" || vehiclePlate == "" ||
        !DateUtil::isValidDate(validUntil) || validUntil < DateUtil::today()) {
        status = PASS_REVOKED;
        return false;
    }
    status = PASS_ACTIVE;
    return true;
}

void VisitorPass::revoke() { status = PASS_REVOKED; }

bool VisitorPass::isValid(const string& time) const {
    return status == PASS_ACTIVE && time <= validUntil;
}

string VisitorPass::getPassId() const { return passId; }
string VisitorPass::getVisitorName() const { return visitorName; }
string VisitorPass::getVehiclePlate() const { return vehiclePlate; }
string VisitorPass::getValidUntil() const { return validUntil; }
PassStatus VisitorPass::getStatus() const { return status; }
void VisitorPass::setStatus(PassStatus newStatus) { status = newStatus; }

void VisitorPass::assignSpace(const string& id) {
    if (id != "") {
        spaceId = id;
    }
}

string VisitorPass::releaseSpace() {
    string released = spaceId;
    spaceId = "";
    return released;
}

string VisitorPass::getSpaceId() const { return spaceId; }

int Violation::nextId = 1;

string Violation::newId() {
    string id = "VIO-" + to_string(nextId);
    nextId++;
    return id;
}

void Violation::setNextId(int value) {
    nextId = (value > 0) ? value : 1;
}

Violation::Violation(const string& id, const string& linkedVehicleId,
                     const string& when, const string& violationReason) {
    violationId = id;
    vehicleId = linkedVehicleId;
    dateTime = when;
    reason = violationReason;
    status = VIOLATION_OPEN;
}

bool Violation::record() const { return reason != "" && vehicleId != ""; }
void Violation::resolve() { status = VIOLATION_RESOLVED; }

Fine Violation::createFine(double amount) const {
    return Fine(Fine::newId(), amount, dateTime, vehicleId, violationId);
}

string Violation::getViolationId() const { return violationId; }
string Violation::getVehicleId() const { return vehicleId; }
string Violation::getDateTime() const { return dateTime; }
string Violation::getReason() const { return reason; }
ViolationStatus Violation::getStatus() const { return status; }

int Fine::nextId = 1;

string Fine::newId() {
    string id = "FIN-" + to_string(nextId);
    nextId++;
    return id;
}

void Fine::setNextId(int value) {
    nextId = (value > 0) ? value : 1;
}

Fine::Fine(const string& id, double fineAmount, const string& issued,
           const string& linkedVehicleId, const string& linkedViolationId) {
    fineId = id;
    amount = fineAmount;
    issueDate = issued;
    status = FINE_UNPAID;
    vehicleId = linkedVehicleId;
    violationId = linkedViolationId;
    waiveReason = "";
}

bool Fine::pay() {
    if (status != FINE_UNPAID) {
        return false;
    }
    status = FINE_PAID;
    return true;
}

void Fine::waive(const string& reason) {
    if (reason != "" && status == FINE_UNPAID) {
        status = FINE_WAIVED;
        waiveReason = reason;
    }
}

string Fine::getFineId() const { return fineId; }
double Fine::getAmount() const { return amount; }
string Fine::getIssueDate() const { return issueDate; }
FineStatus Fine::getStatus() const { return status; }
string Fine::getVehicleId() const { return vehicleId; }
string Fine::getViolationId() const { return violationId; }
string Fine::getWaiveReason() const { return waiveReason; }

void Fine::restoreState(FineStatus newStatus, const string& reason) {
    status = newStatus;
    waiveReason = reason;
}

Payment::Payment(const string& id, double paymentAmount, const string& date,
                 const string& paymentMethod, const string& linkedFineId) {
    paymentId = id;
    amount = paymentAmount;
    paymentDate = date;
    method = paymentMethod;
    status = PAYMENT_COMPLETED;
    fineId = linkedFineId;
}

bool Payment::process(const IPaymentProcessor* processor) {
    if (paymentId == "" || amount <= 0 || method == "") {
        return false;
    }
    if (processor != NULL && !processor->authorize(amount)) {
        return false;
    }
    status = PAYMENT_COMPLETED;
    return true;
}

bool Payment::refund() {
    if (paymentId == "" || amount <= 0 || status == PAYMENT_REFUNDED) {
        return false;
    }
    status = PAYMENT_REFUNDED;
    return true;
}

string Payment::getPaymentId() const { return paymentId; }
string Payment::getFineId() const { return fineId; }
double Payment::getAmount() const { return amount; }
string Payment::getPaymentDate() const { return paymentDate; }
string Payment::getMethod() const { return method; }
PaymentStatus Payment::getStatus() const { return status; }

string Payment::generateReceipt() const {
    ostringstream receipt;
    receipt << "Payment receipt" << endl;
    receipt << "Payment ID: " << paymentId << endl;
    receipt << fixed << setprecision(2);
    receipt << "Amount: " << amount << endl;
    receipt << "Date: " << paymentDate << endl;
    receipt << "Method: " << method;
    return receipt.str();
}
