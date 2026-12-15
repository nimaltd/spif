#!/usr/bin/env python3
"""
Build and run the host tests, then print the result.

Usage:
    python test/run_tests.py            build and run
    python test/run_tests.py --clean    throw the build folder away first

Runs on a PC. No board is involved: the tests replace the HAL calls with stubs
they control, so a 200 ms delay is tested instantly instead of waited out.

Needs cmake and any C compiler. On Windows, "scoop install gcc" gets you one.

This file is not specific to one library. Every NimaLTD repository keeps its
tests as a CMake project of their own, in test/, so it can be dropped into any
of them without editing it.
"""

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

TEST = Path(__file__).resolve().parent
BUILD = TEST / "build"


def find_generator():
    """Prefer Ninja. The default generator on Windows is nmake, which is rarely installed."""
    return ["-G", "Ninja"] if shutil.which("ninja") else []


def run(step, command):
    """Run one step, streaming its output. Returns the exit code."""
    # Flushed, or Python's buffered prints land after the subprocess output.
    print(f"\n>>> {step}", flush=True)
    print(f"    {' '.join(str(c) for c in command)}\n", flush=True)
    return subprocess.run(command, cwd=TEST).returncode


def main():
    parser = argparse.ArgumentParser(description="Build and run the host tests.")
    parser.add_argument("--clean", action="store_true", help="delete the build folder first")
    args = parser.parse_args()

    if shutil.which("cmake") is None:
        print("cmake was not found on PATH. Install it and try again.")
        return 2

    if args.clean and BUILD.exists():
        print(f"removing {BUILD}")
        shutil.rmtree(BUILD)

    configure = ["cmake", "-S", str(TEST), "-B", str(BUILD)]
    configure += find_generator()

    if run("Configure", configure) != 0:
        print("\nConfigure failed. The usual cause is no C compiler on PATH.")
        print("On Windows: scoop install gcc     On Linux: sudo apt install gcc")
        return 2

    if run("Build", ["cmake", "--build", str(BUILD)]) != 0:
        print("\nBuild failed. The warnings above are errors, because the tests use -Werror.")
        return 2

    code = run("Test", ["ctest", "--test-dir", str(BUILD), "--output-on-failure"])

    print()
    if code == 0:
        print("PASS: every check succeeded.")
    else:
        print("FAIL: see the failing lines above. Each one names the assertion that broke.")

    return code


if __name__ == "__main__":
    sys.exit(main())
