#ifndef PARKING_CONTROLLER_H
#define PARKING_CONTROLLER_H

#include "DataStorage.h"
#include "ParkingView.h"
#include "Services.h"

class ParkingController {
private:
    ParkingView view;
    UserService userService;
    PermitService permitService;
    GateService gateService;
    EnforcementService enforcementService;
    DataStorage storage;
    User* currentUser;
    int nextVehicleId;

    void seedDefaultUsers();
    void saveData();

    bool login();
    IPaymentProcessor* createProcessor(const string& methodChoice) const;

    void handleShowSpaces();
    void handleRegisterVehicle();
    void handleRequestPermit();
    void handleManagePermit();
    void handleShowPermitsAndPasses();
    void handleGateEntry();
    void handleRecordViolation();
    void handleFines();
    void handleVisitorPass();
    void handleReleaseSpace();
    void handleManageUsers();
    void handleWaiveOrRefund();

public:
    ParkingController();
    void run();
};

#endif
