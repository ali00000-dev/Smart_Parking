#ifndef MODELS_H
#define MODELS_H

#include "DomainTypes.h"
#include <vector>

class ParkingPermit;
class ParkingSpace;
class VisitorPass;
class Violation;
class Fine;

class IPaymentProcessor {
public:
    virtual ~IPaymentProcessor() = default;
    virtual string getMethodName() const = 0;
    virtual bool authorize(double amount) const = 0;
};

class CardPaymentProcessor : public IPaymentProcessor {
public:
    string getMethodName() const override;
    bool authorize(double amount) const override;
};

class CashPaymentProcessor : public IPaymentProcessor {
public:
    string getMethodName() const override;
    bool authorize(double amount) const override;
};

class WalletPaymentProcessor : public IPaymentProcessor {
public:
    string getMethodName() const override;
    bool authorize(double amount) const override;
};

class Vehicle {
private:
    string vehicleId;
    string plateNumber;
    string make;
    string model;

public:
    Vehicle(const string& id, const string& plate, const string& vehicleMake,
            const string& vehicleModel);
    bool updateDetails(const string& make, const string& model);
    string getPlateNumber() const;
    string getVehicleId() const;
    string getMake() const;
    string getModel() const;
};

class User {
private:
    string userId;
    string name;
    string email;
    string passwordHash;
    bool loggedIn;
    bool active;
    static string hashPassword(const string& password);

public:
    User(const string& id, const string& userName, const string& userEmail,
         const string& password);
    virtual ~User() = default;

    bool login(const string& inputEmail, const string& password);
    virtual void logout() = 0;
    virtual string getRoleName() const = 0;
    virtual bool canAccessMenu(int choice) const = 0;

    string getUserId() const;
    string getName() const;
    string getEmail() const;
    string getPasswordHash() const;
    void setPasswordHash(const string& hash);
    bool isLoggedIn() const;
    bool isActive() const;
    void setActive(bool status);
};

class CampusMember : public User {
private:
    string department;
    vector<Vehicle> vehicles;

public:
    CampusMember(const string& userId, const string& name, const string& email,
                 const string& password, const string& dept);
    virtual ~CampusMember() = default;

    ParkingPermit requestPermit(const string& vehicleId) const;
    vector<ParkingSpace> viewAvailableSpaces(const vector<ParkingSpace>& allSpaces) const;
    bool canAccessMenu(int choice) const override;

    bool addVehicle(const Vehicle& vehicle);
    bool hasVehicle(const string& vehicleId) const;
    bool hasPlate(const string& plateNumber) const;
    int vehicleCount() const;
    string getDepartment() const;
    const vector<Vehicle>& getVehicles() const;
};

class Student : public CampusMember {
private:
    string studentId;

public:
    Student(const string& userId, const string& name, const string& email,
            const string& password, const string& id, const string& dept);
    void logout() override;
    string getRoleName() const override;
    string getStudentId() const;
};

class Staff : public CampusMember {
private:
    string employeeId;

public:
    Staff(const string& userId, const string& name, const string& email,
          const string& password, const string& id, const string& dept);
    void logout() override;
    string getRoleName() const override;
    string getEmployeeId() const;
};

class SecurityOfficer : public User {
private:
    string officerId;

public:
    SecurityOfficer(const string& userId, const string& name, const string& email,
                    const string& password, const string& id);
    bool verifyPermit(const ParkingPermit& permit) const;
    bool verifyVisitorPass(const VisitorPass& pass) const;
    Violation recordViolation(const string& vehicleId, const string& reason) const;
    void logout() override;
    string getRoleName() const override;
    bool canAccessMenu(int choice) const override;
    string getOfficerId() const;
};

class Administrator : public User {
private:
    string adminId;

public:
    Administrator(const string& userId, const string& name, const string& email,
                  const string& password, const string& id);
    bool approvePermit(ParkingPermit& permit) const;
    bool revokePermit(ParkingPermit& permit, const string& reason) const;
    bool manageUser(User& targetUser, bool activeStatus) const;
    VisitorPass issueVisitorPass(const string& passId, const string& visitorName,
                                 const string& plate, const string& validUntil) const;
    void logout() override;
    string getRoleName() const override;
    bool canAccessMenu(int choice) const override;
    string getAdminId() const;
};

class ParkingPermit {
private:
    string permitId;
    string issueDate;
    string expiryDate;
    PermitStatus status;
    string vehicleId;
    string spaceId;
    string revokeReason;
    static int nextId;

public:
    static string newId();
    static void setNextId(int value);
    ParkingPermit(const string& id, const string& linkedVehicleId,
                  const string& issued, const string& expires);
    bool submit() const;
    void approve();
    void revoke(const string& reason);
    bool isValid(const string& date) const;

    string getPermitId() const;
    string getVehicleId() const;
    string getIssueDate() const;
    string getExpiryDate() const;
    string getSpaceId() const;
    string getRevokeReason() const;
    PermitStatus getStatus() const;
    void restoreState(PermitStatus newStatus, const string& assignedSpaceId,
                      const string& reason);
    void assignSpace(const string& id);
    string releaseSpace();
};

class ParkingSpace {
private:
    string spaceId;
    string zone;
    string spaceType;
    SpaceStatus status;

public:
    ParkingSpace(const string& id, const string& spaceZone, const string& type,
                 SpaceStatus initialStatus = SPACE_AVAILABLE);
    void markOccupied();
    void markAvailable();
    bool checkAvailability() const;
    string getSpaceId() const;
    string getZone() const;
    string getSpaceType() const;
};

class VisitorPass {
private:
    string passId;
    string visitorName;
    string vehiclePlate;
    string validUntil;
    PassStatus status;
    string spaceId;

public:
    VisitorPass(const string& id, const string& name, const string& plate,
                const string& expiry);
    bool issue();
    void revoke();
    bool isValid(const string& time) const;
    string getPassId() const;
    string getVisitorName() const;
    string getVehiclePlate() const;
    string getValidUntil() const;
    PassStatus getStatus() const;
    void setStatus(PassStatus newStatus);
    void assignSpace(const string& id);
    string releaseSpace();
    string getSpaceId() const;
};

class Violation {
private:
    string violationId;
    string dateTime;
    string reason;
    ViolationStatus status;
    string vehicleId;
    static int nextId;

public:
    static string newId();
    static void setNextId(int value);
    Violation(const string& id, const string& linkedVehicleId,
              const string& when, const string& violationReason);
    bool record() const;
    void resolve();
    Fine createFine(double amount) const;
    string getViolationId() const;
    string getVehicleId() const;
    string getDateTime() const;
    string getReason() const;
    ViolationStatus getStatus() const;
};

class Fine {
private:
    string fineId;
    double amount;
    string issueDate;
    FineStatus status;
    string vehicleId;
    string violationId;
    string waiveReason;
    static int nextId;

public:
    static string newId();
    static void setNextId(int value);
    Fine(const string& id, double fineAmount, const string& issued,
         const string& linkedVehicleId = "", const string& linkedViolationId = "");
    bool pay();
    void waive(const string& reason);
    string getFineId() const;
    double getAmount() const;
    string getIssueDate() const;
    FineStatus getStatus() const;
    string getVehicleId() const;
    string getViolationId() const;
    string getWaiveReason() const;
    void restoreState(FineStatus newStatus, const string& reason);
};

class Payment {
private:
    string paymentId;
    double amount;
    string paymentDate;
    string method;
    PaymentStatus status;
    string fineId;

public:
    Payment(const string& id, double paymentAmount, const string& date,
            const string& paymentMethod, const string& linkedFineId = "");
    bool process(const IPaymentProcessor* processor = NULL);
    bool refund();
    string generateReceipt() const;
    string getPaymentId() const;
    string getFineId() const;
    double getAmount() const;
    string getPaymentDate() const;
    string getMethod() const;
    PaymentStatus getStatus() const;
};

#endif
