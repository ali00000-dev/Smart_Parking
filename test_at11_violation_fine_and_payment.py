"""AT-11 (FR-10) / AT-05 (FR-05): Violation issuance, fine and payment.

Runs against the real C++ system. Covered:
  AT-11: a Security Officer records a violation for a registered vehicle and a
         fine is created; invalid input and unknown vehicles are rejected.
  AT-05: the driver pays the fine by a supported method and receives a receipt;
         the fine is no longer listed as unpaid.
Appeals / e-mail notifications are not part of the current system.
"""

import unittest

from system_runner import ParkingSystem


class TestAT11ViolationFineAndPayment(unittest.TestCase):
    def setUp(self):
        self.system = ParkingSystem()
        self.system.run(
            ParkingSystem.as_role("student", "2", "LMN4567", "Honda", "Civic"))

    def tearDown(self):
        self.system.close()

    def test_at11_officer_issues_violation_and_fine_is_created(self):
        out = self.system.run(ParkingSystem.as_role(
            "officer", "7", "VEH-1", "Parked in Faculty zone", "50"))
        self.assertIn("Violation recorded. Fine created with ID FIN-1", out)
        self.assertGreaterEqual(len(self.system.read_csv("parking_violations.csv")), 1)

        out = self.system.run(ParkingSystem.as_role("student", "8", "0"))
        self.assertIn("Fine ID: FIN-1 | Vehicle: VEH-1 | Amount: 50", out)

    def test_at11_unregistered_vehicle_and_invalid_amount_are_rejected(self):
        out = self.system.run(ParkingSystem.as_role(
            "officer",
            "7", "VEH-99", "No permit", "50",
            "7", "VEH-1", "No permit", "-5",
        ))
        self.assertIn("Vehicle not found. A violation needs a registered vehicle.", out)
        self.assertIn("Invalid reason or fine amount.", out)
        self.assertNotIn("Fine created", out)

    def test_at11_only_security_officer_can_record_violations(self):
        out = self.system.run(ParkingSystem.as_role("student", "7"))
        self.assertIn("This option is not available for your role.", out)

    def test_at05_driver_pays_fine_and_receives_receipt(self):
        self.system.run(ParkingSystem.as_role(
            "officer", "7", "VEH-1", "Parked in Faculty zone", "50"))

        bad = self.system.run(ParkingSystem.as_role("student", "8", "FIN-1", "Bitcoin"))
        self.assertIn("Unsupported payment method.", bad)

        out = self.system.run(ParkingSystem.as_role("student", "8", "FIN-1", "Card", "8"))
        self.assertIn("Payment receipt", out)
        self.assertIn("Payment ID: PAY-1", out)
        self.assertIn("Amount: 50.00", out)
        self.assertIn("Method: Card", out)
        self.assertIn("You have no unpaid fines.", out)


if __name__ == "__main__":
    unittest.main(verbosity=2)
