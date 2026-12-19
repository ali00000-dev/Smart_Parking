#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include "Services.h"

// Handles loading and saving all system data as local CSV files (SRP)
class DataStorage
{
private:
    string filePrefix;

    // CSV formatting and safe parsing helpers
    string escapeCsv(const string& value) const;
    vector<string> parseCsvLine(const string& line) const;
    string formatAmount(double amount) const;
    int extractIdNumber(const string& id) const;

    // Enum <-> readable text converters
    string permitStatusToString(PermitStatus status) const;
    PermitStatus stringToPermitStatus(const string& text) const;
    string spaceStatusToString(SpaceStatus status) const;
    SpaceStatus stringToSpaceStatus(const string& text) const;
    string passStatusToString(PassStatus status) const;
    PassStatus stringToPassStatus(const string& text) const;
    string violationStatusToString(ViolationStatus status) const;
    ViolationStatus stringToViolationStatus(const string& text) const;
    string fineStatusToString(FineStatus status) const;
    FineStatus stringToFineStatus(const string& text) const;
    string paymentStatusToString(PaymentStatus status) const;
    PaymentStatus stringToPaymentStatus(const string& text) const;

    // Per-entity save methods
    bool saveUsers(const UserService& userService) const;
    bool saveVehicles(const UserService& userService) const;
    bool savePermits(const PermitService& permitService) const;
    bool saveVisitorPasses(const PermitService& permitService) const;
    bool saveSpaces(const GateService& gateService) const;
    bool saveViolations(const EnforcementService& enforcementService) const;
    bool saveFines(const EnforcementService& enforcementService) const;
    bool savePayments(const EnforcementService& enforcementService) const;

    // Per-entity load methods
    bool loadUsers(UserService& userService);
    void loadVehicles(UserService& userService, int& nextVehicleId);
    void loadPermits(PermitService& permitService);
    void loadVisitorPasses(PermitService& permitService);
    void loadSpaces(GateService& gateService);
    void loadViolations(EnforcementService& enforcementService);
    void loadFines(EnforcementService& enforcementService);
    void loadPayments(EnforcementService& enforcementService);

public:
    DataStorage(const string& prefix = "parking_");

    // Returns false if no saved user data exists yet (first run)
    bool loadAll(UserService& userService,
                 PermitService& permitService,
                 GateService& gateService,
                 EnforcementService& enforcementService,
                 int& nextVehicleId);

    // Returns true if all 8 CSV files were written successfully
    bool saveAll(const UserService& userService,
                 const PermitService& permitService,
                 const GateService& gateService,
                 const EnforcementService& enforcementService) const;
};

#endif
