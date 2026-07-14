"""Small bridge for the existing Python Agent to call the C++ Harness.

The adapter deliberately has no dependency on the mini-agent internals. It can
later be wrapped by a mini-agent tool without coupling the two projects.
"""

import json
import subprocess
from pathlib import Path
from typing import Iterable, Union


class GameHarnessClient:
    def __init__(self, executable):
        self.executable = str(executable)

    def replay(self, actions: Iterable[int]) -> dict:
        completed = subprocess.run(
            [self.executable, "run", *(str(action) for action in actions), "--json"],
            capture_output=True,
            text=True,
            check=False,
        )
        payload = {
            "ok": completed.returncode == 0,
            "exit_code": completed.returncode,
            "stdout": completed.stdout,
            "stderr": completed.stderr,
        }
        if completed.returncode == 0:
            try:
                payload["result"] = json.loads(completed.stdout.splitlines()[-1])
            except (ValueError, IndexError):
                pass
        return payload

    def run_regression(self, scenario_dir) -> dict:
        completed = subprocess.run(
            [self.executable, "test", str(scenario_dir), "--json"],
            capture_output=True,
            text=True,
            check=False,
        )
        payload = {
            "ok": completed.returncode == 0,
            "exit_code": completed.returncode,
            "stdout": completed.stdout,
            "stderr": completed.stderr,
        }
        if completed.stdout.strip():
            try:
                payload["result"] = json.loads(completed.stdout.strip().splitlines()[-1])
            except ValueError:
                pass
        return payload


def main() -> None:
    import argparse

    parser = argparse.ArgumentParser()
    parser.add_argument("executable")
    parser.add_argument("actions", nargs="*", type=int)
    args = parser.parse_args()
    print(json.dumps(GameHarnessClient(args.executable).replay(args.actions), indent=2))


if __name__ == "__main__":
    main()
