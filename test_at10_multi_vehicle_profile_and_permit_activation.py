"""AT-10 (FR-09): Multi-Vehicle Profile & Digital Permit Activation."""

import unittest
from datetime import date, datetime
from decimal import Decimal

from parking_system import (
    Administrator,
    GateController,
    ParkingSpace,
    Payment,
    PermitStatus,
    SlotManager,
    Student,
    Vehicle,
)


class TestAT10MultiVehicleProfileAndPermitActivation(unittest.TestCase):
    """Automated acceptance test AT-10 (traceable to FR-09 / UC1, UC2, UC5)."""

    def setUp(self) -> None:
        zone_202_spaces = [
            ParkingSpace(space_id=f"B-{num}", zone="202", space_type="Student")
            for num in range(14, 26)
        ]
        self.slot_manager = SlotManager(zone_202_spaces)
        self.gate_controller = GateController(self.slot_manager)
        self.student = Student(
            user_id="U-100",
            name="Omar Youssry",
            email="omar@campus.edu",
            password="securePassword123",
            student_id="20256109",
            department="Computer Science",
        )
        self.admin = Administrator(
            user_id="U-300",
            name="Admin Tarek",
            email="admin@campus.edu",
            password="adminPassword123",
            admin_id="ADM-01",
        )

    def test_at10_multi_vehicle_profile_and_permit_activation(self) -> None:
        """Max 3 vehicles enforced, Active Vehicle updates ALPR whitelist, permit activates."""
        self.student.add_vehicle(Vehicle("V-1", "AAA-1111", "Toyota", "Corolla"))
        self.student.add_vehicle(Vehicle("V-2", "BBB-2222", "Hyundai", "Elantra"))
        self.student.add_vehicle(Vehicle("V-3", "XYZ-9876", "Honda", "Civic"))
        self.assertEqual(len(self.student.vehicles), 3)

        # Adding a 4th vehicle must be rejected
        with self.assertRaises(ValueError):
            self.student.add_vehicle(Vehicle("V-4", "CCC-4444", "Kia", "Cerato"))

        old_plate = self.student.set_active_vehicle("V-3")
        self.assertEqual(old_plate, "AAA-1111")
        self.assertEqual(self.student.get_active_vehicle().get_plate_number(), "XYZ-9876")

        # Request permit, pay, activate, and sync whitelist
        permit = self.student.request_permit("V-3", "202", date(2026, 9, 1), date(2027, 1, 31))
        payment = Payment("PAY-101", Decimal("15.00"), datetime(2026, 9, 1, 10, 0), "Card")
        self.assertTrue(payment.process())
        self.admin.approve_permit(permit)
        self.gate_controller.sync_active_vehicle_plate(old_plate, "XYZ-9876", "202", permit)

        self.assertEqual(permit.status, PermitStatus.ACTIVE)
        self.assertIn("XYZ-9876", self.gate_controller.whitelist)
        self.assertNotIn("AAA-1111", self.gate_controller.whitelist)


if __name__ == "__main__":
    unittest.main(verbosity=2)
