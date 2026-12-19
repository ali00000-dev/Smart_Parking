"""AT-01 (FR-01): Interactive Zone-Based Campus Map color thresholds."""

import unittest

from parking_system import MapService, ParkingSpace, SpaceStatus


def _build_zone_spaces(
    zone: str, total: int, occupied: int, prefix: str = "S"
) -> list[ParkingSpace]:
    """Helper to generate spaces with a specified occupancy count."""
    spaces = []
    for idx in range(1, total + 1):
        status = SpaceStatus.OCCUPIED if idx <= occupied else SpaceStatus.AVAILABLE
        spaces.append(
            ParkingSpace(
                space_id=f"{prefix}-{idx:02d}",
                zone=zone,
                space_type="Standard",
                status=status,
            )
        )
    return spaces


class TestAT01InteractiveZoneMapColors(unittest.TestCase):
    """Automated acceptance test AT-01 (traceable to FR-01 / UC3)."""

    def test_at01_interactive_zone_map_colors(self) -> None:
        """45% -> Green, 85% -> Yellow (>80%), 100% -> Red."""
        zone_101 = _build_zone_spaces("101", total=20, occupied=9)    # 45%
        zone_202 = _build_zone_spaces("202", total=20, occupied=17)   # 85%
        zone_303 = _build_zone_spaces("303", total=20, occupied=20)   # 100%

        self.assertEqual(MapService.get_zone_color(zone_101), "Green")
        self.assertEqual(MapService.get_zone_color(zone_202), "Yellow")
        self.assertEqual(MapService.get_zone_color(zone_303), "Red")


if __name__ == "__main__":
    unittest.main(verbosity=2)
