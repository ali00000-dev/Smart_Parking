#include "ParkingController.h"

ParkingController::ParkingController() {
    currentUser = NULL;
    nextVehicleId = 1;

    bool loadedExisting = storage.loadAll(userService, permitService,
                                          gateService, enforcementService,
                                          nextVehicleId);
    if (!loadedExisting) {
        seedDefaultUsers();
        saveData();
    }
}

void ParkingController::seedDefaultUsers() {
    userService.addUser(new Administrator("USR-1", "System Admin", "admin@campus.edu",
                                          "admin123", "ADM-1"));
    userService.addUser(new Student("USR-2", "Sample Student", "student@campus.edu",
                                    "student123", "STU-1001", "Software Engineering"));
    userService.addUser(new Staff("USR-3", "Dr. Hany", "staff@campus.edu",
                                  "staff123", "EMP-501", "Computer Science"));
    userService.addUser(new SecurityOfficer("USR-4", "Sample Officer", "officer@campus.edu",
                                            "officer123", "OFF-1"));
}

void ParkingController::saveData() {
    if (!storage.saveAll(userService, permitService,
                         gateService, enforcementService)) {
        view.showMessage("Warning: Could not save data to CSV files.");
    }
}

bool ParkingController::login() {
    view.showLoginScreen();
    int attempts = 0;
    currentUser = NULL;
    while (currentUser == NULL && attempts < 3) {
        string email = view.askWord("Email: ");
        if (email == "" || email == "exit") {
            return false;
        }
        string password = view.askWord("Password: ");
        currentUser = userService.authenticate(email, password);
        if (currentUser == NULL) {
            attempts++;
            view.showMessage("Wrong email/password or account suspended.");
        }
    }
    if (currentUser == NULL) {
        view.showMessage("Too many failed attempts. Goodbye.");
        return false;
    }
    view.showMessage("Login successful. Welcome " + currentUser->getName() + " (" +
                     currentUser->getRoleName() + ").");
    return true;
}

IPaymentProcessor* ParkingController::createProcessor(const string& methodChoice) const {
    if (methodChoice == "Card" || methodChoice == "card") {
        return new CardPaymentProcessor();
    }
    if (methodChoice == "Wallet" || methodChoice == "wallet") {
        return new WalletPaymentProcessor();
    }
    if (methodChoice == "Cash" || methodChoice == "cash") {
        return new CashPaymentProcessor();
    }
    return NULL;
}

void ParkingController::handleShowSpaces() {
    CampusMember* member = dynamic_cast<CampusMember*>(currentUser);
    if (member != NULL) {
        view.showSpaces(member->viewAvailableSpaces(gateService.getSpaces()));
        return;
    }
    view.showSpaces(gateService.getSpaces());
}

void ParkingController::handleRegisterVehicle() {
    CampusMember* member = dynamic_cast<CampusMember*>(currentUser);
    if (member == NULL) {
        return;
    }
    if (member->vehicleCount() >= MAX_VEHICLES) {
        view.showMessage("You can register up to 3 vehicles only.");
        return;
    }
    string plate = view.askWord("Enter plate number (no spaces): ");
    if (plate == "" || userService.plateExists(plate)) {
        view.showMessage("Plate number is empty or already registered.");
        return;
    }
    string make = view.askWord("Enter make: ");
    string model = view.askWord("Enter model: ");
    string id = "VEH-" + to_string(nextVehicleId);
    if (member->addVehicle(Vehicle(id, plate, make, model))) {
        nextVehicleId++;
        view.showMessage("Vehicle registered with ID " + id);
        saveData();
    }
}

void ParkingController::handleRequestPermit() {
    CampusMember* member = dynamic_cast<CampusMember*>(currentUser);
    if (member == NULL) {
        return;
    }
    string vehicleId = view.askWord("Enter vehicle ID: ");
    if (!member->hasVehicle(vehicleId)) {
        view.showMessage("Vehicle not found. Register it first (option 2).");
        return;
    }
    string permitId = permitService.submitPermit(*member, vehicleId);
    if (permitId == "") {
        view.showMessage("This vehicle already has a pending or active permit.");
        return;
    }
    view.showMessage("Permit request submitted with ID " + permitId + " and Pending status.");
    saveData();
}

void ParkingController::handleManagePermit() {
    Administrator* admin = dynamic_cast<Administrator*>(currentUser);
    if (admin == NULL) {
        return;
    }
    string action = view.askWord("Action (approve/revoke): ");
    string permitId = view.askWord("Enter permit ID: ");
    if (action == "approve") {
        if (permitService.approvePermit(*admin, permitId)) {
            view.showMessage("Permit approved successfully.");
            saveData();
        } else {
            view.showMessage("Permit not found or not in Pending status.");
        }
    } else if (action == "revoke") {
        string reason = view.askLine("Enter revocation reason: ");
        if (permitService.revokePermit(*admin, permitId, reason)) {
            int idx = permitService.findPermitIndex(permitId);
            if (idx >= 0 && permitService.getPermits()[idx].getSpaceId() != "") {
                gateService.releasePermitSpace(permitService.getPermits()[idx]);
            }
            view.showMessage("Permit revoked successfully.");
            saveData();
        } else {
            view.showMessage("Could not revoke permit (invalid ID or empty reason).");
        }
    } else {
        view.showMessage("Unknown action.");
    }
}

void ParkingController::handleShowPermitsAndPasses() {
    view.showPermits(permitService.getPermits());
    view.showVisitorPasses(permitService.getVisitorPasses());
}

void ParkingController::handleGateEntry() {
    SecurityOfficer* officer = dynamic_cast<SecurityOfficer*>(currentUser);
    if (officer == NULL) {
        return;
    }
    string type = view.askWord("Check type (permit/visitor): ");
    if (type == "permit") {
        string permitId = view.askWord("Enter permit ID: ");
        int idx = permitService.findPermitIndex(permitId);
        if (idx < 0) {
            view.showMessage("Access denied: permit not found.");
            return;
        }
        ParkingPermit& permit = permitService.getPermits()[idx];
        bool isStaffOwner = userService.isStaffVehicle(permit.getVehicleId());
        if (!officer->verifyPermit(permit)) {
            view.showMessage("Access denied: permit not approved or expired.");
            return;
        }
        bool alreadyAssigned = (permit.getSpaceId() != "");
        string spaceId = gateService.verifyAndAssignForPermit(*officer, permit, isStaffOwner);
        if (spaceId == "") {
            view.showMessage("Access granted, but no matching space is available.");
            return;
        }
        if (!alreadyAssigned) {
            saveData();
        }
        view.showMessage("Access granted. Assigned space: " + spaceId);
    } else if (type == "visitor") {
        string passId = view.askWord("Enter visitor pass ID: ");
        int idx = permitService.findPassIndex(passId);
        if (idx < 0) {
            view.showMessage("Access denied: visitor pass not found.");
            return;
        }
        VisitorPass& pass = permitService.getVisitorPasses()[idx];
        string spaceId = gateService.verifyAndAssignForVisitor(*officer, pass);
        if (spaceId == "") {
            view.showMessage("Access denied: invalid pass or no visitor space available.");
            return;
        }
        view.showMessage("Visitor access granted. Assigned visitor space: " + spaceId);
        saveData();
    } else {
        view.showMessage("Unknown check type.");
    }
}

void ParkingController::handleReleaseSpace() {
    string id = view.askWord("Enter permit ID or visitor pass ID to release its space: ");
    int permitIdx = permitService.findPermitIndex(id);
    if (permitIdx >= 0) {
        ParkingPermit& permit = permitService.getPermits()[permitIdx];
        if (permit.getSpaceId() == "") {
            view.showMessage("This permit has no assigned space.");
            return;
        }
        string spaceId = gateService.releasePermitSpace(permit);
        view.showMessage("Space " + spaceId + " is now available.");
        saveData();
        return;
    }
    int passIdx = permitService.findPassIndex(id);
    if (passIdx < 0) {
        view.showMessage("Permit or visitor pass not found.");
        return;
    }
    VisitorPass& pass = permitService.getVisitorPasses()[passIdx];
    if (pass.getSpaceId() == "") {
        view.showMessage("This visitor pass has no assigned space.");
        return;
    }
    string spaceId = gateService.releaseVisitorSpace(pass);
    view.showMessage("Space " + spaceId + " is now available.");
    saveData();
}

void ParkingController::handleRecordViolation() {
    SecurityOfficer* officer = dynamic_cast<SecurityOfficer*>(currentUser);
    if (officer == NULL) {
        return;
    }
    string vehicleId = view.askWord("Enter vehicle ID: ");
    if (!userService.vehicleExists(vehicleId)) {
        view.showMessage("Vehicle not found. A violation needs a registered vehicle.");
        return;
    }
    string reason = view.askLine("Enter reason: ");
    double amount = view.askAmount("Enter fine amount: ");
    string fineId = enforcementService.issueViolationWithFine(*officer, vehicleId,
                                                                reason, amount);
    if (fineId == "") {
        view.showMessage("Invalid reason or fine amount.");
        return;
    }
    view.showMessage("Violation recorded. Fine created with ID " + fineId);
    saveData();
}

void ParkingController::handleFines() {
    CampusMember* member = dynamic_cast<CampusMember*>(currentUser);
    if (member == NULL) {
        return;
    }
    if (view.showUnpaidFines(enforcementService.getUnpaidFinesForMember(*member)) == 0) {
        view.showMessage("You have no unpaid fines.");
        return;
    }
    string fineId = view.askWord("Enter fine ID to pay: ");
    string method = view.askWord("Payment method (Card/Cash/Wallet): ");
    IPaymentProcessor* processor = createProcessor(method);
    if (processor == NULL) {
        view.showMessage("Unsupported payment method.");
        return;
    }
    string receipt = "";
    bool paid = enforcementService.payMemberFine(*member, fineId, *processor, receipt);
    delete processor;
    if (paid) {
        saveData();
        view.showMessage(receipt);
    } else {
        view.showMessage("Payment failed or fine not found.");
    }
}

void ParkingController::handleVisitorPass() {
    Administrator* admin = dynamic_cast<Administrator*>(currentUser);
    if (admin == NULL) {
        return;
    }
    string visitorName = view.askWord("Enter visitor name (no spaces): ");
    string plate = view.askWord("Enter vehicle plate: ");
    string validUntil = view.askWord("Enter valid until (YYYY-MM-DD): ");
    string passId = permitService.issueVisitorPass(*admin, visitorName, plate, validUntil);
    if (passId != "") {
        saveData();
        view.showMessage("Visitor pass issued with ID " + passId);
    } else {
        view.showMessage("Failed to issue visitor pass. Use a valid future date as YYYY-MM-DD.");
    }
}

void ParkingController::handleManageUsers() {
    Administrator* admin = dynamic_cast<Administrator*>(currentUser);
    if (admin == NULL) {
        return;
    }
    view.showUsers(userService.getAllUsers());
    string userId = view.askWord("Enter user ID to toggle status: ");
    User* target = userService.findById(userId);
    if (target == NULL) {
        view.showMessage("User not found.");
        return;
    }
    if (admin->manageUser(*target, !target->isActive())) {
        saveData();
        view.showMessage("Updated status for " + target->getName() + " to " +
                         (target->isActive() ? "Active." : "Suspended."));
    } else {
        view.showMessage("Cannot modify your own admin account.");
    }
}

void ParkingController::handleWaiveOrRefund() {
    string action = view.askWord("Action (waive/refund): ");
    if (action == "waive") {
        view.showUnpaidFines(enforcementService.getAllFines());
        string fineId = view.askWord("Enter fine ID to waive: ");
        string reason = view.askLine("Enter waive reason: ");
        if (enforcementService.waiveFine(fineId, reason)) {
            saveData();
            view.showMessage("Fine waived successfully.");
        } else {
            view.showMessage("Fine not found, already settled, or empty reason.");
        }
    } else if (action == "refund") {
        view.showPayments(enforcementService.getAllPayments());
        string paymentId = view.askWord("Enter payment ID to refund: ");
        if (enforcementService.refundPayment(paymentId)) {
            saveData();
            view.showMessage("Payment refunded successfully.");
        } else {
            view.showMessage("Payment not found or already refunded.");
        }
    } else {
        view.showMessage("Unknown action.");
    }
}

void ParkingController::run() {
    while (login()) {
        int choice = -1;
        while (choice != 0) {
            view.showMainMenu();
            choice = view.askChoice();
            if (choice < 0 || choice > 12) {
                view.showMessage("Invalid option. Please enter a number from the menu.");
                choice = -1;
                continue;
            }
            if (choice != 0 && !currentUser->canAccessMenu(choice)) {
                view.showMessage("This option is not available for your role.");
                continue;
            }
            if (choice == 1) handleShowSpaces();
            else if (choice == 2) handleRegisterVehicle();
            else if (choice == 3) handleRequestPermit();
            else if (choice == 4) handleManagePermit();
            else if (choice == 5) handleShowPermitsAndPasses();
            else if (choice == 6) handleGateEntry();
            else if (choice == 7) handleRecordViolation();
            else if (choice == 8) handleFines();
            else if (choice == 9) handleVisitorPass();
            else if (choice == 10) handleReleaseSpace();
            else if (choice == 11) handleManageUsers();
            else if (choice == 12) handleWaiveOrRefund();
        }
        currentUser->logout();
        view.showMessage("[" + currentUser->getRoleName() + "] " + currentUser->getName() +
                         " logged out successfully.");
        currentUser = NULL;
    }
    saveData();
    view.showMessage("Thank you for using Smart Campus Parking System.");
}
