# Smart Campus Parking & Permit Management System

**Phase 3 — C++ Prototype (MVC & SOLID Architecture)**

## Implemented Scope
- **Requirement 1 — Object-Oriented Architecture (MVC & SOLID):**
  - **Model (`DomainTypes.h`, `DateUtil.cpp`, `Models.h`, `Models.cpp`):** Implements all 12 classes from the SRS Class Diagram (`User`, `Student`, `Staff`, `SecurityOfficer`, `Administrator`, `Vehicle`, `ParkingPermit`, `ParkingSpace`, `VisitorPass`, `Violation`, `Fine`, `Payment`), plus `CampusMember` (DRY/ISP) and `IPaymentProcessor` (`Card`, `Cash`, `Wallet` via OCP/DIP).
  - **Services (`Services.h`, `Services.cpp`):** `UserService`, `PermitService`, `GateService`, and `EnforcementService` separating business workflows from data models (SRP).
  - **View (`ParkingView.h`, `ParkingView.cpp`):** Console UI and input/output formatting.
  - **Controller (`ParkingController.h`, `ParkingController.cpp`):** Menu routing and session orchestration.
- **Requirement 2 — Core Feature Execution:**
  - Role-based authentication & account status management.
  - Vehicle registration (up to 3 vehicles per `CampusMember`).
  - Permit lifecycle (`Pending` -> `Approved` / `Revoked`) and visitor pass issuance.
  - Gate verification and zone-based space allocation (`Reserved` for Staff, `Regular` for Students, `Visitor` for Visitors) + space release.
  - Violation recording, fine generation, payment processing with receipt generation, fine waiving, and payment refunds.

## Build & Run
```bash
g++ -std=c++11 -Wall -Wextra -pedantic DateUtil.cpp Models.cpp Services.cpp DataStorage.cpp ParkingView.cpp ParkingController.cpp main.cpp -o SmartCampusParking
./SmartCampusParking