"""AT-03 (FR-03): Automated Number Plate Recognition (ANPR) & Entry Management."""

import unittest
from datetime import date, datetime

from parking_system import (
    Administrator,
    GateController,
    ParkingPermit,
    ParkingSpace,
    SlotManager,
    Student,
)


class TestAT03ANPREntryAndBarrierControl(unittest.TestCase):
    """Automated acceptance test AT-03 (traceable to FR-03 / UC9, UC10)."""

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

    def test_at03_anpr_entry_and_barrier_control(self) -> None:
        """Validates ABC-1234, logs entry token, opens gate under 1.5s; denies unregistered."""
        permit = ParkingPermit(
            permit_id="PRM-ABC",
            owner_id=self.student.user_id,
            vehicle_id="V-1",
            zone_id="202",
            issue_date=date(2026, 9, 1),
            expiry_date=date(2027, 6, 30),
        )
        self.admin.approve_permit(permit)
        self.gate_controller.register_plate("ABC-1234", "202", permit)

        entry_time = datetime(2026, 12, 19, 9, 0)
        result = self.gate_controller.process_entry("ABC-1234", "202", entry_time)

        self.assertTrue(result["authorized"])
        self.assertEqual(result["plate"], "ABC-1234")
        self.assertTrue(result["token"].startswith("TKN-ABC-1234-"))
        self.assertTrue(result["barrier_open"])
        self.assertLess(result["latency_seconds"], 1.5)
        self.assertEqual(len(self.gate_controller.entry_logs), 1)

        # Negative check: unregistered plate must be denied without logging entry
        denied = self.gate_controller.process_entry("UNR-0000", "202", entry_time)
        self.assertFalse(denied["authorized"])
        self.assertFalse(denied["barrier_open"])
        self.assertEqual(len(self.gate_controller.entry_logs), 1)


if __name__ == "__main__":
    unittest.main(verbosity=2)
