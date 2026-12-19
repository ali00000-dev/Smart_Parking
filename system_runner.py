"""Helper that builds the real C++ system and drives it through stdin/stdout.

The acceptance tests never re-implement any logic: every assertion is made
on what the compiled SmartCampusParking program actually prints/stores.
"""

import atexit
import os
import shutil
import subprocess
import tempfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
SOURCES = [
    "DateUtil.cpp", "Models.cpp", "Services.cpp", "DataStorage.cpp",
    "ParkingView.cpp", "ParkingController.cpp", "main.cpp",
]
ACCOUNTS = {
    "admin": ("admin@campus.edu", "admin123"),
    "student": ("student@campus.edu", "student123"),
    "staff": ("staff@campus.edu", "staff123"),
    "officer": ("officer@campus.edu", "officer123"),
}

_build_dir = None
_binary = None


def build_system():
    """Compile the project once per test run (same flags as the README)."""
    global _build_dir, _binary
    if _binary is not None:
        return _binary
    override = os.environ.get("SMART_PARKING_BIN")
    if override:
        _binary = os.path.abspath(override)
        return _binary
    _build_dir = tempfile.mkdtemp(prefix="parking_build_")
    atexit.register(cleanup_build)
    _binary = os.path.join(_build_dir, "SmartCampusParking")
    cmd = ["g++", "-std=c++11", "-Wall", "-Wextra", "-pedantic"]
    cmd += [os.path.join(ROOT, s) for s in SOURCES] + ["-o", _binary]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError("Build failed:\n" + result.stderr)
    return _binary


def cleanup_build():
    if _build_dir:
        shutil.rmtree(_build_dir, ignore_errors=True)


class ParkingSystem:
    """One isolated installation (its own CSV files) of the real program."""

    def __init__(self):
        self.binary = build_system()
        self.workdir = tempfile.mkdtemp(prefix="parking_data_")

    def close(self):
        shutil.rmtree(self.workdir, ignore_errors=True)

    @staticmethod
    def as_role(role, *lines):
        """Lines typed by one user: login, the given inputs, then logout (0)."""
        email, password = ACCOUNTS[role]
        return [email, password] + list(lines) + ["0"]

    def run(self, *sessions):
        """Run the program once; each session is a list from as_role()."""
        lines = [line for session in sessions for line in session] + ["exit"]
        result = subprocess.run(
            [self.binary], input="\n".join(lines) + "\n", cwd=self.workdir,
            capture_output=True, text=True, timeout=20,
        )
        return result.stdout

    def read_csv(self, name):
        path = os.path.join(self.workdir, name)
        if not os.path.exists(path):
            return []
        with open(path, newline="") as handle:
            return [line.rstrip("\n") for line in handle if line.strip()]
