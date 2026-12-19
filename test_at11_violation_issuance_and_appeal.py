"""AT-11 (FR-10): Digital Violation Issuance & Appeal Handling."""

import unittest
from datetime import date, datetime
from decimal import Decimal

from parking_system import (
    Administrator,
    GateController,
    NotificationService,
    ParkingPermit,
    ParkingSpace,
    SecurityOfficer,
    SlotManager,
    ViolationController,
    ViolationStatus,
)


class TestAT11ViolationIssuanceAndAppeal(unittest.TestCase):
    """Automated acceptance test AT-11 (traceable to FR-10 / UC12..UC16)."""

    def setUp(self) -> None:
        zone_202_spaces = [
            ParkingSpace(space_id=f"B-{num}", zone="202", space_type="Student")
            for num in range(14, 26)
        ]
        self.slot_manager = SlotManager(zone_202_spaces)
        self.gate_controller = GateController(self.slot_manager)
        self.notifications = NotificationService()
        self.violation_controller = ViolationController(self.gate_controller, self.notifications)
        self.officer = SecurityOfficer(
            user_id="U-200",
            name="Officer Adel",
            email="security@campus.edu",
            password="officerPassword123",
            officer_id="OFF-07",
        )
        self.admin = Administrator(
            user_id="U-300",
            name="Admin Tarek",
            email="admin@campus.edu",
            password="adminPassword123",
            admin_id="ADM-01",
        )

    def test_at11_violation_issuance_and_appeal(self) -> None:
        """Flags LMN-4567 in Zone 101, sends alerts, and queues submitted appeal."""
        student_permit = ParkingPermit(
            permit_id="PRM-LMN",
            owner_id="U-150",
            vehicle_id="V-99",
            zone_id="202",  # Valid only for Student Zone 202, NOT Faculty Zone 101
            issue_date=date(2026, 9, 1),
            expiry_date=date(2027, 6, 30),
        )
        self.admin.approve_permit(student_permit)
        self.gate_controller.register_plate("LMN-4567", "202", student_permit)

        violation = self.violation_controller.scan_and_issue_violation(
            officer=self.officer,
            violation_id="VIO-001",
            plate_number="LMN-4567",
            zone_id="101",
            driver_email="driver@campus.edu",
            photo_proof="evidence/lmn4567_zone101.jpg",
            fine_amount=Decimal("50.00"),
            scan_time=datetime(2026, 12, 19, 10, 30),
        )

        self.assertIsNotNone(violation)
        self.assertEqual(violation.reason, "Unauthorized Zone")
        self.assertEqual(violation.photo_proof, "evidence/lmn4567_zone101.jpg")
        self.assertEqual(violation.status, ViolationStatus.UNPAID)
        self.assertEqual(violation.fine.amount, Decimal("50.00"))
        self.assertEqual(len(self.notifications.emails), 1)
        self.assertEqual(len(self.notifications.push_alerts), 1)

        # Driver appeals -> ticket moves to Under Review and enters Admin queue (UC16)
        self.violation_controller.submit_appeal("VIO-001", "Faculty lot sign was obscured.")
        self.assertEqual(violation.status, ViolationStatus.UNDER_REVIEW)
        self.assertIn("VIO-001", self.violation_controller.appeal_queue)


if __name__ == "__main__":
    unittest.main(verbosity=2)
