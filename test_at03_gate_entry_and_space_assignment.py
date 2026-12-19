"""AT-03 (FR-03) / AT-02 (FR-02): Gate entry validation and space assignment.

Runs against the real C++ system. Covered:
  AT-03: an approved permit is validated at the gate and entry is granted;
         pending / unknown permits are denied.
  AT-02: entry assigns an open stall of the right zone type, the stall
         becomes Occupied, and is Available again after release.
"""

import unittest

from system_runner import ParkingSystem


class TestGateEntryAndSpaceAssignment(unittest.TestCase):
    def setUp(self):
        self.system = ParkingSystem()
        # Student with an approved permit (PRM-1 / VEH-1)
        self.system.run(
            ParkingSystem.as_role("student", "2", "ABC1234", "Toyota", "Corolla",
                                  "3", "VEH-1"),
            ParkingSystem.as_role("admin", "4", "approve", "PRM-1"),
        )

    def tearDown(self):
        self.system.close()

    def test_at03_approved_permit_is_granted_and_gets_regular_space(self):
        out = self.system.run(ParkingSystem.as_role("officer", "6", "permit", "PRM-1"))
        self.assertIn("Access granted. Assigned space: SP-101", out)

    def test_at03_pending_and_unknown_permits_are_denied(self):
        self.system.run(
            ParkingSystem.as_role("student", "2", "DEF5678", "Kia", "Rio", "3", "VEH-2"))
        out = self.system.run(ParkingSystem.as_role(
            "officer", "6", "permit", "PRM-2", "6", "permit", "PRM-99"))
        self.assertIn("Access denied: permit not approved or expired.", out)
        self.assertIn("Access denied: permit not found.", out)
        self.assertNotIn("Access granted", out)

    def test_at03_staff_member_gets_reserved_zone_space(self):
        self.system.run(
            ParkingSystem.as_role("staff", "2", "STF0001", "Nissan", "Sunny", "3", "VEH-2"),
            ParkingSystem.as_role("admin", "4", "approve", "PRM-2"),
        )
        out = self.system.run(ParkingSystem.as_role("officer", "6", "permit", "PRM-2"))
        self.assertIn("Access granted. Assigned space: SP-201", out)

    def test_at02_space_becomes_occupied_then_available_after_release(self):
        before = self.system.run(ParkingSystem.as_role("officer", "1"))
        self.assertIn("Space SP-101 | Zone: 202 | Type: Regular | Status: Available", before)

        self.system.run(ParkingSystem.as_role("officer", "6", "permit", "PRM-1"))
        occupied = self.system.run(ParkingSystem.as_role("officer", "1"))
        self.assertIn("Space SP-101 | Zone: 202 | Type: Regular | Status: Occupied", occupied)
        self.assertIn("Space SP-102 | Zone: 202 | Type: Regular | Status: Available", occupied)

        released = self.system.run(ParkingSystem.as_role("officer", "10", "PRM-1", "1"))
        self.assertIn("Space SP-101 is now available.", released)
        self.assertIn("Space SP-101 | Zone: 202 | Type: Regular | Status: Available", released)


if __name__ == "__main__":
    unittest.main(verbosity=2)
