from collections import Counter
from pathlib import Path
import re
import subprocess
import sys
import unittest

EVENT = re.compile(
    r"(\d+)ms (\d+) (has taken a fork|is eating|is sleeping|is thinking|is dead)"
)


class SimulationTests(unittest.TestCase):
    def run_simulation(self, count, *args, timeout=8):
        result = subprocess.run(
            [str(BINARY), str(count), *map(str, args)],
            capture_output=True,
            text=True,
            timeout=timeout,
        )
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stderr, "")
        events = []
        for line in result.stdout.splitlines():
            match = EVENT.fullmatch(line)
            self.assertIsNotNone(match, line)
            timestamp, philosopher, action = match.groups()
            events.append((int(timestamp), int(philosopher), action))
        self.assertTrue(events)
        timestamps = [timestamp for timestamp, _, _ in events]
        self.assertEqual(timestamps, sorted(timestamps))
        for _, philosopher, _ in events:
            self.assertIn(philosopher, range(1, count + 1))
        return events

    def assert_first_death_is_final(self, events, deadline):
        deaths = [event for event in events if event[2] == "is dead"]
        self.assertEqual(deaths, [events[-1]], events)
        self.assertEqual(events[-1][2], "is dead")
        self.assertGreaterEqual(events[-1][0], deadline)
        self.assertLessEqual(events[-1][0], deadline + 300)

    def assert_each_philosopher_ate(self, events, count, quota):
        meals = Counter()
        forks = Counter()
        for _, philosopher, action in events:
            self.assertNotEqual(action, "is dead")
            if action == "has taken a fork":
                forks[philosopher] += 1
            elif action == "is eating":
                self.assertEqual(forks[philosopher], 2)
                forks[philosopher] = 0
                meals[philosopher] += 1
        self.assertEqual(meals, {philosopher: quota for philosopher in range(1, count + 1)})

    def test_one_philosopher_takes_one_fork(self):
        events = self.run_simulation(1, 80, 20, 20, 1)
        self.assertEqual(
            [(philo, action) for _, philo, action in events],
            [(1, "has taken a fork"), (1, "is dead")],
        )
        self.assert_first_death_is_final(events, 80)

    def test_two_philosophers_finish_quota_before_death_deadline(self):
        events = self.run_simulation(2, 6_000, 20, 20, 2, timeout=4)
        self.assert_each_philosopher_ate(events, 2, 2)

    def test_philosopher_who_reached_quota_is_no_longer_monitored(self):
        # The last meal finishes after the first philosopher's original deadline.
        events = self.run_simulation(2, 900, 600, 20, 1)
        self.assert_each_philosopher_ate(events, 2, 1)

    def test_death_while_eating_is_reported_with_a_quota(self):
        events = self.run_simulation(2, 120, 800, 20, 2)
        self.assertIn("is eating", [action for _, _, action in events])
        self.assert_first_death_is_final(events, 120)

    def test_death_while_eating_is_reported_without_a_quota(self):
        events = self.run_simulation(2, 120, 800, 20)
        self.assertIn("is eating", [action for _, _, action in events])
        self.assert_first_death_is_final(events, 120)

    def test_odd_number_of_philosophers_all_reach_quota(self):
        events = self.run_simulation(31, 2_000, 10, 10, 3)
        self.assert_each_philosopher_ate(events, 31, 3)


if __name__ == "__main__":
    BINARY = Path(sys.argv.pop(1)).resolve()
    unittest.main(verbosity=2)
