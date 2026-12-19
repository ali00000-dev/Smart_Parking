"""AT-10 (FR-09): Multi-Vehicle Profile & Digital Permit Activation.

Runs against the real C++ system. Covered from the SRS criteria:
  1. Max 3 vehicles per Campus Member (4th is rejected).
  3. A permit is requested (Pending), approved by the Admin (Approved),
     and the state survives a restart (saved to CSV).
"""

import unittest

from system_runner import ParkingSystem


class TestAT10VehicleLimitAndPermitActivation(unittest.TestCase):
    def setUp(self):
        self.system = ParkingSystem()

    def tearDown(self):
        self.system.close()

    @staticmethod
    def register(plate, make, model):
        return ["2", plate, make, model]

    def test_at10_max_three_vehicles_then_permit_activation(self):
        student = ParkingSystem.as_role(
            "student",
            *self.register("AAA1111", "Toyota", "Corolla"),
            *self.register("BBB2222", "Hyundai", "Elantra"),
            *self.register("XYZ9876", "Honda", "Civic"),
            "2",                      # 4th registration attempt
            "3", "VEH-3",             # request permit for the 3rd vehicle
            "3", "VEH-3",             # duplicate request must be refused
        )
        out = self.system.run(student)

        for vehicle_id in ("VEH-1", "VEH-2", "VEH-3"):
            self.assertIn("Vehicle registered with ID " + vehicle_id, out)
        self.assertIn("You can register up to 3 vehicles only.", out)
        self.assertNotIn("VEH-4", out)
        self.assertIn("Permit request submitted with ID PRM-1 and Pending status.", out)
        self.assertIn("This vehicle already has a pending or active permit.", out)

        admin = ParkingSystem.as_role("admin", "4", "approve", "PRM-1", "5")
        out = self.system.run(admin)
        self.assertIn("Permit approved successfully.", out)
        self.assertIn("Permit ID: PRM-1 | Vehicle ID: VEH-3 | Status: Approved", out)

        # State is persisted: a fresh program start still sees the approved permit
        out = self.system.run(ParkingSystem.as_role("admin", "5"))
        self.assertIn("Permit ID: PRM-1 | Vehicle ID: VEH-3 | Status: Approved", out)
        self.assertGreaterEqual(len(self.system.read_csv("parking_vehicles.csv")), 3)

    def test_at10_permit_for_unregistered_vehicle_is_rejected(self):
        out = self.system.run(ParkingSystem.as_role("student", "3", "VEH-99"))
        self.assertIn("Vehicle not found. Register it first (option 2).", out)
        self.assertNotIn("Permit request submitted", out)

    def test_at10_duplicate_plate_is_rejected(self):
        out = self.system.run(ParkingSystem.as_role(
            "student",
            *self.register("AAA1111", "Toyota", "Corolla"),
            *self.register("AAA1111", "Kia", "Rio"),
        ))
        self.assertIn("Plate number is empty or already registered.", out)


if __name__ == "__main__":
    unittest.main(verbosity=2)
