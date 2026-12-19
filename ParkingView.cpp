#include "ParkingView.h"

string ParkingView::permitStatusText(PermitStatus status) const {
    if (status == PERMIT_PENDING) return "Pending";
    if (status == PERMIT_APPROVED) return "Approved";
    if (status == PERMIT_REVOKED) return "Revoked";
    if (status == PERMIT_EXPIRED) return "Expired";
    return "Unknown";
}

string ParkingView::passStatusText(PassStatus status) const {
    if (status == PASS_ACTIVE) return "Active";
    if (status == PASS_REVOKED) return "Revoked";
    if (status == PASS_EXPIRED) return "Expired";
    return "Unknown";
}

void ParkingView::showLoginScreen() const {
    cout << endl;
    cout << "===== LOGIN =====" << endl;
    cout << "Demo accounts:" << endl;
    cout << "  admin@campus.edu   / admin123    (Administrator)" << endl;
    cout << "  student@campus.edu / student123  (Student)" << endl;
    cout << "  staff@campus.edu   / staff123    (Staff)" << endl;
    cout << "  officer@campus.edu / officer123  (Security Officer)" << endl;
    cout << "Type exit as the email to close the program." << endl;
}

void ParkingView::showMainMenu() const {
    cout << endl;
    cout << "===== SMART CAMPUS PARKING SYSTEM =====" << endl;
    cout << "1. Show parking spaces" << endl;
    cout << "2. Register a vehicle (Student/Staff)" << endl;
    cout << "3. Request a parking permit (Student/Staff)" << endl;
    cout << "4. Approve or revoke a permit (Admin)" << endl;
    cout << "5. Show permits & visitor passes" << endl;
    cout << "6. Verify permit or visitor pass at gate (Security)" << endl;
    cout << "7. Record a violation (Security)" << endl;
    cout << "8. View and pay fines (Student/Staff)" << endl;
    cout << "9. Issue a visitor pass (Admin)" << endl;
    cout << "10. Release a parking space (Security)" << endl;
    cout << "11. Manage user account status (Admin)" << endl;
    cout << "12. Waive a fine or refund a payment (Admin)" << endl;
    cout << "0. Logout" << endl;
    cout << "Choose: ";
}

void ParkingView::showMessage(const string& message) const {
    cout << message << endl;
}

void ParkingView::showSpaces(const vector<ParkingSpace>& spaces) const {
    cout << endl;
    cout << "--- Parking Spaces ---" << endl;
    for (int i = 0; i < (int)spaces.size(); i++) {
        cout << "Space " << spaces[i].getSpaceId();
        cout << " | Zone: " << spaces[i].getZone();
        cout << " | Type: " << spaces[i].getSpaceType();
        if (spaces[i].checkAvailability()) {
            cout << " | Status: Available" << endl;
        } else {
            cout << " | Status: Occupied" << endl;
        }
    }
}

void ParkingView::showPermits(const vector<ParkingPermit>& permits) const {
    if (permits.size() == 0) {
        showMessage("There are no permit requests yet.");
        return;
    }
    cout << endl;
    cout << "--- Permit Requests ---" << endl;
    for (int i = 0; i < (int)permits.size(); i++) {
        cout << "Permit ID: " << permits[i].getPermitId();
        cout << " | Vehicle ID: " << permits[i].getVehicleId();
        cout << " | Status: " << permitStatusText(permits[i].getStatus());
        if (permits[i].getSpaceId() != "") {
            cout << " | Space: " << permits[i].getSpaceId();
        }
        if (permits[i].getRevokeReason() != "") {
            cout << " | Reason: " << permits[i].getRevokeReason();
        }
        cout << endl;
    }
}

void ParkingView::showVisitorPasses(const vector<VisitorPass>& passes) const {
    if (passes.size() == 0) {
        showMessage("There are no visitor passes yet.");
        return;
    }
    cout << endl;
    cout << "--- Visitor Passes ---" << endl;
    for (int i = 0; i < (int)passes.size(); i++) {
        cout << "Pass ID: " << passes[i].getPassId();
        cout << " | Visitor: " << passes[i].getVisitorName();
        cout << " | Plate: " << passes[i].getVehiclePlate();
        cout << " | Valid Until: " << passes[i].getValidUntil();
        cout << " | Status: " << passStatusText(passes[i].getStatus());
        if (passes[i].getSpaceId() != "") {
            cout << " | Space: " << passes[i].getSpaceId();
        }
        cout << endl;
    }
}

int ParkingView::showUnpaidFines(const vector<Fine>& fines) const {
    int unpaid = 0;
    cout << endl;
    cout << "--- Unpaid Fines ---" << endl;
    for (int i = 0; i < (int)fines.size(); i++) {
        if (fines[i].getStatus() == FINE_UNPAID) {
            cout << "Fine ID: " << fines[i].getFineId();
            cout << " | Vehicle: " << fines[i].getVehicleId();
            cout << " | Amount: " << fines[i].getAmount() << endl;
            unpaid++;
        }
    }
    return unpaid;
}

void ParkingView::showUsers(const vector<User*>& users) const {
    cout << endl;
    cout << "--- System Users ---" << endl;
    for (int i = 0; i < (int)users.size(); i++) {
        cout << "User ID: " << users[i]->getUserId();
        cout << " | Name: " << users[i]->getName();
        cout << " | Role: " << users[i]->getRoleName();
        cout << " | Active: " << (users[i]->isActive() ? "Yes" : "Suspended") << endl;
    }
}

void ParkingView::showPayments(const vector<Payment>& payments) const {
    if (payments.size() == 0) {
        showMessage("No recorded payments.");
        return;
    }
    cout << endl;
    cout << "--- Payments ---" << endl;
    for (int i = 0; i < (int)payments.size(); i++) {
        cout << "Payment ID: " << payments[i].getPaymentId();
        cout << " | Fine ID: " << payments[i].getFineId();
        cout << " | Amount: " << payments[i].getAmount();
        cout << " | Status: "
             << (payments[i].getStatus() == PAYMENT_COMPLETED ? "Completed" : "Refunded")
             << endl;
    }
}

string ParkingView::askWord(const string& prompt) const {
    string word = "";
    cout << prompt;
    cin >> word;
    return word;
}

string ParkingView::askLine(const string& prompt) const {
    string line = "";
    cout << prompt;
    cin.ignore(1000, '\n');
    getline(cin, line);
    return line;
}

double ParkingView::askAmount(const string& prompt) const {
    double amount;
    cout << prompt;
    cin >> amount;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return amount;
}

int ParkingView::askChoice() const {
    int choice;
    cin >> choice;
    if (cin.fail()) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return choice;
}
