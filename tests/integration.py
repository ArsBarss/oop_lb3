from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unittest


EXECUTABLE = Path(sys.argv.pop(1)).resolve()
PROJECT = Path(__file__).resolve().parents[1]


def save_bytes(payload, version=2):
    checksum = 14695981039346656037
    for byte in payload:
        checksum = ((checksum ^ byte) * 1099511628211) & ((1 << 64) - 1)
    return f"ROBOT3-V{version} {checksum}\n".encode() + payload


class IntegrationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name)
        for name in ("keys.cfg", "style.cfg", "levels.txt"):
            shutil.copyfile(PROJECT / name, self.directory / name)
        self.save = self.directory / "game.sav"

    def play(self, *commands, settings=(0, 0, 0)):
        result = subprocess.run(
            [EXECUTABLE], input="\n".join(map(str, (*settings, *commands))) + "\n",
            cwd=self.directory, capture_output=True, text=True, timeout=15, check=True,
        )
        return result.stdout + result.stderr

    def snapshot(self):
        data = self.save.read_bytes()
        self.assertTrue(data.startswith(b"ROBOT3-V2 "))
        return data.split(b"\n", 1)[1]

    def test_fixed_transition_save_and_load_from_menu(self):
        result = self.play(1, 1, 0, "c 1", "w", *["u 1"] * 4, "k", "q", 2, "q", 0,
                           settings=(15, 1, 1))
        self.assertIn("Entering level 2", result)
        self.assertEqual(result.count("XP: 20/30"), 3)
        self.assertIn("MP: 50/50", result)
        self.assertIn("Loaded", result)
        self.assertIn("\033[1;32m@", result)
        self.assertIn("Entering level 2", (self.directory / "info.log").read_text())
        self.assertIn("passable", (self.directory / "errors.log").read_text())
        self.snapshot()

    def test_round_trip_state_in_all_modes(self):
        for mode in (1, 2, 3):
            with self.subTest(mode=mode):
                self.play(1, mode, 2, "c 3", "u 1", "v 4", "k", "q", 0)
                data = self.snapshot()
                result = self.play(2, "l", "k", "q", 0)
                self.assertEqual(result.count("Loaded"), 2)
                self.assertEqual(self.snapshot(), data)
        self.assertFalse(any(self.directory.glob("*.log")))

    def test_next_random_turn_is_identical_after_load(self):
        self.play(1, 3, 2, "c 3", "k", "q", 0)
        baseline = self.save.read_bytes()
        self.play(2, "p", "k", "q", 0)
        uninterrupted_next_turn = self.snapshot()
        self.save.write_bytes(baseline)
        result = self.play(2, "l", "p", "k", "q", 0)
        self.assertIn("Turn effect:", result)
        self.assertEqual(self.snapshot(), uninterrupted_next_turn)

    def test_invalid_load_preserves_live_game(self):
        self.save.write_text("bad", encoding="ascii")
        result = self.play(1, 1, 0, "c 3", "u 1", "l", "u 1", "q", 0, settings=(15, 0, 0))
        self.assertIn("Version or checksum mismatch", result)
        self.assertIn("Shield(30)", result)
        self.assertIn("MP: 34/50", result)
        self.assertIn("checksum mismatch", (self.directory / "events.log").read_text())

    def test_semantically_invalid_snapshot_with_correct_checksum(self):
        self.play(1, 1, 0, "c 3", "k", "q", 0)
        snapshot = self.snapshot()
        invalid = [
            (re.sub(rb"robot PLAYER1 1 1 \d+", b"robot PLAYER1 1 1 999", snapshot), "rank limits"),
            (snapshot.replace(b"robot ENEMY1 1 2 ", b"robot ENEMY1 1 1 "), "enemy position"),
            (snapshot.replace(b"abilities 1\n2 0", b"abilities 1\n2 9", 1), "upgrade count"),
            (snapshot.replace(b"factory 8", b"factory 0"), "factory countdown"),
        ]
        for data, message in invalid:
            with self.subTest(message=message):
                self.assertNotEqual(data, snapshot)
                self.save.write_bytes(save_bytes(data))
                output = self.play(2, 0)
                self.assertIn(message, output)
                self.assertNotIn("Loaded", output)

    def test_restore_upgraded_ability_effects_and_inventory(self):
        self.play(1, 1, 0, "c 3", "k", "q", 0)
        snapshot = self.snapshot()
        # Фикстура проверяет редкую комбинацию, которую трудно получить за короткую партию.
        snapshot = snapshot.replace(b"robot PLAYER1 1 1 100 50 0 1 0",
                                    b"robot PLAYER1 1 1 95 50 5 2 0")
        snapshot = snapshot.replace(b"abilities 1\n2 0\nstatuses 0\ninventory 0",
                                    b"abilities 1\n2 1\nstatuses 2\n0 2 1\n3 7 0\ninventory 2 1 0")
        self.save.write_bytes(save_bytes(snapshot))
        result = self.play(2, "k", "q", 0)
        self.assertIn("Slow(2), Shield(7)", result)
        self.assertEqual(self.snapshot(), snapshot)
        result = self.play(2, "u 1", "i 1", "q", 0)
        self.assertIn("HP: 110/110", result)
        self.assertIn("Shield(12)", result)
        self.assertIn("MP: 55/55", result)

    def test_level_transition_preserves_progress_and_applies_status_rule(self):
        self.play(1, 1, 0, "c 1", "k", "q", 0)
        data = self.snapshot()
        data = data.replace(b"robot PLAYER1 1 1 100 50 0 1 0",
                            b"robot PLAYER1 1 1 95 30 25 2 0")
        data = data.replace(b"abilities 1\n0 0\nstatuses 0",
                            b"abilities 1\n0 1\nstatuses 1\n3 7 0", 1)
        data = data.replace(b"robot ENEMY1 1 2 40 ", b"robot ENEMY1 1 2 10 ")
        for difficulty in (0, 2):
            with self.subTest(difficulty=difficulty):
                state = data
                if difficulty:
                    state = re.sub(rb"^1 0 ", b"1 2 ", state)
                    state = state.replace(b"match 0 0 0 ", b"match 0 0 15 ", 1)
                self.save.write_bytes(save_bytes(state))
                result = self.play(2, "u 1", "k", "q", 0)
                self.assertIn("Entering level 2", result)
                self.assertIn("Rank raised to 3", result)
                updated = self.snapshot()
                self.assertIn(b"robot PLAYER1 1 1 120 60 5 3 1", updated)
                self.assertIn(b"abilities 1\n0 1", updated)
                player = updated.split(b"robot PLAYER1 ", 1)[1].split(b"enemies ", 1)[0]
                status_rows = player.split(b"statuses ", 1)[1].split(b"inventory ", 1)[0]
                shields = re.findall(rb"^3 (\d+) 0$", status_rows, flags=re.M)
                if difficulty:
                    # Новый случайный щит может сложиться с сохранённым.
                    self.assertTrue(shields)
                    self.assertGreaterEqual(int(shields[0]), 7)
                else:
                    self.assertFalse(shields)
                self.assertEqual("Upgrade Area strike" in result, difficulty == 0)

    def test_single_ability_limit_survives_reload(self):
        self.play(1, 1, 0, "c 3", "u 1", "k", "q", 0)
        state = re.sub(rb"^1 0 ", b"1 2 ", self.snapshot())
        state = state.replace(b"match 0 1 0 ", b"match 0 1 15 ", 1)
        self.save.write_bytes(save_bytes(state))
        result = self.play(2, "u 1", "k", "q", 0)
        self.assertIn("One ability per turn", result)
        self.assertIn(b"robot PLAYER1 1 1 100 42", self.snapshot())

    def test_random_mode_stops_at_five_and_infinite_continues(self):
        for mode in (2, 3):
            with self.subTest(mode=mode):
                self.play(1, mode, 0, "c 1", "k", "q", 0)
                data = self.snapshot()
                data = data.replace(b"match 0 0 0 ", b"match 4 0 0 ", 1)
                # Оставляем одного врага рядом с игроком перед завершающим ударом.
                data = re.sub(rb"enemies \d+\n.*?messages ", b"enemies 1\n"
                              b"robot ENEMY1 1 2 10 30 0 1 0\nabilities 1\n2 0\n"
                              b"statuses 0\nmessages ", data, count=1, flags=re.S)
                # Клетка рядом с игроком могла оказаться случайной стеной.
                field = data.index(b"field 12 12\n")
                row_start = field + len(b"field 12 12\n")
                cells = data[row_start:].splitlines(keepends=True)
                cells[14] = b"0 1 1 0\n"
                self.save.write_bytes(save_bytes(data[:row_start] + b"".join(cells)))
                output = self.play(2, "u 1", "q" if mode == 3 else 0, 0)
                self.assertIn("Level 5", output)
                self.assertIn("Victory" if mode == 2 else "Entering level 6", output)

    def test_missing_save_does_not_interrupt_play(self):
        output = self.play(1, 1, 0, "c 3", "u 1", "l", "u 1", "q", 0)
        self.assertIn("Cannot open game.sav", output)
        self.assertIn("Shield(30)", output)

    def test_legacy_import_then_save_v2(self):
        maps = (self.directory / "levels.txt").read_bytes()
        payload = b"1 0 12345 1\n" + maps + b"2\nchoose 3 -1 -1 1\nuse 1 -1 -1 1\n"
        self.save.write_bytes(save_bytes(payload, version=1))
        result = self.play(2, "k", "q", 0)
        self.assertIn("Loaded", result)
        self.assertIn("Shield(15)", result)
        self.snapshot()

    def test_keys_fallback_and_valid_remap(self):
        keys = self.directory / "keys.cfg"
        original = keys.read_text()
        for invalid in ("", "up=w\ndown=w", "up=w\nup=x"):
            keys.write_text(invalid)
            self.assertIn("Invalid keys.cfg", self.play(0))
        keys.write_text(original.replace("choose=c", "choose=x"))
        output = self.play(1, 1, 0, "x 3", "u 1", "q", 0)
        self.assertIn("Shield(15)", output)
        self.assertNotIn("Invalid keys.cfg", output)

    def test_style_fallback(self):
        (self.directory / "style.cfg").write_text("bad")
        self.assertIn("Invalid style.cfg", self.play(0, settings=(0, 0, 1)))

    def test_victory_and_defeat(self):
        levels = self.directory / "levels.txt"
        levels.write_text("1\n" + "\n".join(levels.read_text().splitlines()[1:13]))
        self.assertIn("Victory", self.play(1, 1, 0, "c 1", *["u 1"] * 4, 0))
        self.assertIn("Defeat", self.play(1, 1, 0, "c 1", *["p"] * 17, 0))


if __name__ == "__main__":
    unittest.main(verbosity=2)
