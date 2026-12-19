"""AT-04 (FR-04): Automated Tariff Calculation Engine."""

import unittest
from datetime import datetime
from decimal import Decimal

from parking_system import TariffEngine


class TestAT04AutomatedTariffCalculation(unittest.TestCase):
    """Automated acceptance test AT-04 (traceable to FR-04 / UC9, UC18)."""

    def setUp(self) -> None:
        self.tariff_engine = TariffEngine(
            grace_minutes=15,
            base_hourly_rate=Decimal("2.00"),
            peak_multiplier=Decimal("1.5"),
            subscriber_discount_rate=Decimal("0.20"),
        )

    def test_at04_automated_tariff_calculation(self) -> None:
        """3 hr 10 min peak subscriber stay (ceiling rounding) + 15-min grace check."""
        entry = datetime(2026, 12, 19, 8, 0)
        exit_time = datetime(2026, 12, 19, 11, 10)  # 3 hrs 10 min (190 min)

        # Rounding policy: ceiling to full hour -> 4 hrs * $2.00 * 1.5 * (1 - 0.20) = $9.60
        quote = self.tariff_engine.calculate_fee(
            entry_time=entry,
            exit_time=exit_time,
            is_peak=True,
            is_subscriber=True,
        )
        self.assertEqual(quote["duration_minutes"], 190)
        self.assertEqual(quote["billed_hours"], 4)
        self.assertEqual(quote["subtotal"], Decimal("12.00"))
        self.assertEqual(quote["discount"], Decimal("2.40"))
        self.assertEqual(quote["total_fee"], Decimal("9.60"))

        # Within 15-minute grace period -> $0.00
        grace_quote = self.tariff_engine.calculate_fee(
            entry_time=entry,
            exit_time=datetime(2026, 12, 19, 8, 12),
            is_peak=True,
            is_subscriber=False,
        )
        self.assertEqual(grace_quote["total_fee"], Decimal("0.00"))


if __name__ == "__main__":
    unittest.main(verbosity=2)
