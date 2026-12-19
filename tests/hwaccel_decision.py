#!/usr/bin/env -S uv run --script
"""Test when Linux browser sources turn hardware acceleration off, without CEF or OBS."""
import argparse
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--output-dir", type=Path, required=True)
parser.add_argument("--compiler", default="c++")
args = parser.parse_args()
args.output_dir.mkdir(parents=True, exist_ok=True)
executable = args.output_dir.resolve() / "hwaccel-decision"
subprocess.run([args.compiler, "-std=c++20", "-Wall", "-Wextra", "-Werror",
                str(Path(__file__).with_name("hwaccel-decision.cpp")), "-o", str(executable)], check=True)
subprocess.run([str(executable)], check=True, timeout=5)
