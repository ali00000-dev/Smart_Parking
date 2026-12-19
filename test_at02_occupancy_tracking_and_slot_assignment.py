"""AT-02 (FR-02): Real-Time Occupancy Tracking & Spot Assignment."""

import time
import unittest

from parking_system import ParkingSpace, SlotManager, SpaceStatus


class TestAT02OccupancyTrackingAndSlotAssignment(unittest.TestCase):
    """Automated acceptance test AT-02 (traceable to FR-02 / UC10, UC3)."""

    def setUp(self) -> None:
        self.zone_202_spaces = [
            ParkingSpace(space_id=f"B-{num}", zone="202", space_type="Student")
            for num in range(14, 26)  # B-14 through B-25 (12 open slots)
        ]
        self.slot_manager = SlotManager(self.zone_202_spaces)

    def test_at02_occupancy_tracking_and_slot_assignment(self) -> None:
        """Assigns Stall B-14, decrements count 12 -> 11 in under 2 seconds."""
        self.assertEqual(self.slot_manager.get_available_count("202"), 12)

        start = time.perf_counter()
        assigned_slot = self.slot_manager.assign_optimal_slot("202")
        elapsed = time.perf_counter() - start

        self.assertIsNotNone(assigned_slot)
        self.assertEqual(assigned_slot.space_id, "B-14")
        self.assertEqual(assigned_slot.status, SpaceStatus.OCCUPIED)
        self.assertEqual(self.slot_manager.get_available_count("202"), 11)
        self.assertLess(elapsed, 2.0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
