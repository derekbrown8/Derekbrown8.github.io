"""Build and run the C++ projects with GCC or Clang and the Python standard library."""
from pathlib import Path
import argparse
import os
import subprocess

ROOT = Path(__file__).resolve().parent
TARGETS = ("tests", "matching-engine", "market-data", "market-making")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("target", choices=(*TARGETS, "all"), default="all", nargs="?")
    parser.add_argument("--runs", type=int, default=1, help="repetitions of each benchmark")
    parser.add_argument("--debug", action="store_true", help="enable libstdc++ debug iterators")
    args = parser.parse_args()
    if args.runs < 1:
        parser.error("--runs must be positive")
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    flags = ["-std=c++20", "-pthread", "-Wall", "-Wextra", "-Wpedantic"]
    flags += ["-O0", "-g", "-D_GLIBCXX_DEBUG"] if args.debug else ["-O3"]
    for name in TARGETS if args.target == "all" else [args.target]:
        binary = build / (name + (".exe" if os.name == "nt" else ""))
        print(f"\n[{name}]", flush=True)
        subprocess.run([os.getenv("CXX", "g++"), *flags, ROOT / name / "main.cpp",
                        "-o", binary], check=True)
        for _ in range(args.runs if name in ("market-data", "matching-engine") else 1):
            subprocess.run([binary], timeout=120, check=True)


if __name__ == "__main__":
    main()
