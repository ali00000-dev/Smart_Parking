#ifndef PARKING_VIEW_H
#define PARKING_VIEW_H

#include "Models.h"
#include <iostream>

class ParkingView {
private:
    string permitStatusText(PermitStatus status) const;
    string passStatusText(PassStatus status) const;

public:
    void showLoginScreen() const;
    void showMainMenu() const;
    void showMessage(const string& message) const;
    void showSpaces(const vector<ParkingSpace>& spaces) const;
    void showPermits(const vector<ParkingPermit>& permits) const;
    void showVisitorPasses(const vector<VisitorPass>& passes) const;
    int showUnpaidFines(const vector<Fine>& fines) const;
    void showUsers(const vector<User*>& users) const;
    void showPayments(const vector<Payment>& payments) const;
    string askWord(const string& prompt) const;
    string askLine(const string& prompt) const;
    double askAmount(const string& prompt) const;
    int askChoice() const;
};

#endif
