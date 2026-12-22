from collections import Counter
from pathlib import Path
import re
import select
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

    def test_events_are_visible_before_the_simulation_ends(self):
        with subprocess.Popen([BINARY, "1", "5000", "10", "10"],
                              stdout=subprocess.PIPE, text=True) as child:
            try:
                self.assertTrue(select.select([child.stdout], [], [], 2)[0])
                self.assertRegex(child.stdout.readline(), r"^\d+ms 1 has taken a fork\n$")
                self.assertIsNone(child.poll())
            finally:
                child.terminate()
                child.wait(timeout=2)

    def test_deadline_is_checked_across_the_whole_table(self):
        result = subprocess.run([BINARY.parent / "tests/test_state"],
                                capture_output=True, text=True, timeout=2)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, "100ms 2 is dead\n")

    def test_failed_start_joins_workers_and_releases_initialized_mutexes(self):
        result = subprocess.run([BINARY.parent / "tests/test_faults"],
                                capture_output=True, text=True, timeout=5)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout, "")
        self.assertEqual(result.stderr.splitlines(),
                         ["Error: could not start all philosophers."] * 5)

    def test_invalid_arguments_never_start_workers(self):
        cases = [[], [2, 100, 10], [2, 100, 10, 10, 1, 1], [201, 100, 10, 10]]
        for index in range(5):
            for value in ("", "0", "-1", "x", "1.5", "2147483648", "9" * 100):
                args = [2, 100, 10, 10, 1]
                args[index] = value
                cases.append(args)
        for args in cases:
            with self.subTest(args=args):
                result = subprocess.run([BINARY, *map(str, args)], capture_output=True, timeout=2)
                self.assertEqual(result.returncode, 1)
                self.assertEqual(result.stdout, b"")
                self.assertTrue(result.stderr)

    def test_maximum_table_completes(self):
        events = self.run_simulation(200, 5000, 5, 5, 2)
        self.assert_each_philosopher_ate(events, 200, 2)

    def test_deadline_during_sleep_interrupts_the_pause(self):
        events = self.run_simulation(2, 150, 25, 10000, 2, timeout=2)
        self.assertIn("is sleeping", [action for _, _, action in events])
        self.assert_first_death_is_final(events, 150)

    def test_neighbours_never_eat_at_the_same_time(self):
        for count in (2, 3, 4, 5, 8, 11):
            with self.subTest(count=count):
                events = self.run_simulation(count, 3000, 12, 4, 6)
                self.assert_each_philosopher_ate(events, count, 6)
                busy_until = {}
                for timestamp, number, action in events:
                    if action == "is eating":
                        for fork in (number - 1, number % count):
                            self.assertGreaterEqual(timestamp, busy_until.get(fork, 0))
                            busy_until[fork] = timestamp + 12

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
