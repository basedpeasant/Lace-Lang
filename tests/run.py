#!/usr/bin/env python3
"""Program-level regression tests for the Lace compiler.

Each directory under tests/cases/ is a test case containing main.lace and
expected.stdout (plus optional expected.stderr and expected.exit, default 0).
Tests compile the program in an isolated temporary directory, run the
resulting binary, and compare stdout, stderr (if expected.stderr exists), and
exit status.

By default the compiler is built from the committed bootstrap/lace.c using the
system C compiler, so running the tests does not involve the Rust bootstrap.
"""

from __future__ import annotations

import argparse
import difflib
import os
import shlex
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES_DIR = ROOT / "tests" / "cases"
CORE = ROOT / "lace" / "core.lace"
BOOTSTRAP_C = ROOT / "bootstrap" / "lace.c"

COMPILE_TIMEOUT = 120
RUN_TIMEOUT = 10


def build_compiler(workdir: Path) -> Path:
    compiler = workdir / "lace-bootstrap"
    cc = os.environ.get("CC", "cc")
    cmd = [cc, "-std=c99", "-fno-builtin", "-g", str(BOOTSTRAP_C), "-o", str(compiler)]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        sys.stderr.write(result.stdout)
        sys.stderr.write(result.stderr)
        raise SystemExit("failed to build compiler from bootstrap/lace.c")
    return compiler


def run_case(name: str, case_dir: Path, compiler: Path, scratch_root: Path):
    """Return (ok, message, actual_stdout, expected_stdout, actual_stderr, expected_stderr).

    Output fields are None when the case did not run a compiled program
    (compile-error or failure before execution). expected_stderr is None when
    the case has no expected.stderr file."""
    with tempfile.TemporaryDirectory(dir=scratch_root, prefix=f"{name}-") as tmp:
        workdir = Path(tmp)
        skip_files = (
            "expected.stdout",
            "expected.stderr",
            "expected.exit",
            "expect_compile_error.txt",
            "compiler_args.txt",
            "binary_name.txt",
        )
        for item in case_dir.iterdir():
            if item.is_file() and item.name not in skip_files:
                shutil.copy2(item, workdir / item.name)
            elif item.is_dir():
                shutil.copytree(item, workdir / item.name)
        if CORE.exists() and not (workdir / "core.lace").exists():
            shutil.copy2(CORE, workdir / "core.lace")
        # Make the repository standard library available to tests without
        # overwriting any std/ fixtures supplied by the case itself.
        repo_std = ROOT / "std"
        if repo_std.exists():
            for src_file in repo_std.rglob("*"):
                if src_file.is_file():
                    rel = src_file.relative_to(repo_std)
                    dst = workdir / "std" / rel
                    if not dst.exists():
                        dst.parent.mkdir(parents=True, exist_ok=True)
                        shutil.copy2(src_file, dst)

        args_path = case_dir / "compiler_args.txt"
        compiler_args = shlex.split(args_path.read_text()) if args_path.exists() else ["main.lace"]
        bin_name_path = case_dir / "binary_name.txt"
        binary_name = bin_name_path.read_text().strip() if bin_name_path.exists() else "out"

        try:
            comp = subprocess.run(
                [str(compiler)] + compiler_args,
                cwd=workdir,
                capture_output=True,
                text=True,
                timeout=COMPILE_TIMEOUT,
            )
        except subprocess.TimeoutExpired:
            return False, "compiler timed out", None, None, None, None

        error_expect_path = case_dir / "expect_compile_error.txt"
        if error_expect_path.exists():
            if comp.returncode == 0:
                return False, "expected compilation to fail, but it succeeded", None, None, None, None
            needle = error_expect_path.read_text().strip()
            combined = comp.stdout + comp.stderr
            if needle and needle not in combined:
                tail = "\n".join(combined.splitlines()[-25:])
                return False, f"compiler error did not contain {needle!r}:\n{tail}", None, None, None, None
            return True, "", None, None, None, None

        if comp.returncode != 0:
            tail = "\n".join((comp.stdout + comp.stderr).splitlines()[-25:])
            return False, f"compiler failed (exit {comp.returncode}):\n{tail}", None, None, None, None

        binary = workdir / binary_name
        if not binary.exists():
            return False, "compiler succeeded but produced no ./out binary", None, None, None, None

        try:
            run = subprocess.run(
                [str(binary)],
                cwd=workdir,
                capture_output=True,
                timeout=RUN_TIMEOUT,
            )
        except subprocess.TimeoutExpired:
            return False, "program timed out", None, None, None, None

        expected_stdout_path = case_dir / "expected.stdout"
        expected = expected_stdout_path.read_bytes() if expected_stdout_path.exists() else b""
        expected_stderr_path = case_dir / "expected.stderr"
        expected_err = expected_stderr_path.read_bytes() if expected_stderr_path.exists() else None
        if run.stdout != expected:
            got = run.stdout.decode("utf-8", "replace")
            want = expected.decode("utf-8", "replace")
            diff = "".join(
                difflib.unified_diff(
                    want.splitlines(keepends=True),
                    got.splitlines(keepends=True),
                    fromfile="expected.stdout",
                    tofile="actual.stdout",
                )
            )
            return False, f"stdout mismatch:\n{diff}", run.stdout, expected, run.stderr, expected_err

        exit_path = case_dir / "expected.exit"
        expected_exit = int(exit_path.read_text().strip()) if exit_path.exists() else 0
        if run.returncode != expected_exit:
            return False, f"exit code mismatch: expected {expected_exit}, got {run.returncode}", run.stdout, expected, run.stderr, expected_err

        if expected_err is not None:
            if run.stderr != expected_err:
                got_err = run.stderr.decode("utf-8", "replace")
                want_err = expected_err.decode("utf-8", "replace")
                diff = "".join(
                    difflib.unified_diff(
                        want_err.splitlines(keepends=True),
                        got_err.splitlines(keepends=True),
                        fromfile="expected.stderr",
                        tofile="actual.stderr",
                    )
                )
                return False, f"stderr mismatch:\n{diff}", run.stdout, expected, run.stderr, expected_err

        return True, "", run.stdout, expected, run.stderr, expected_err


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", type=Path, help="use an existing compiler binary instead of building bootstrap/lace.c")
    parser.add_argument("--filter", help="only run cases whose name contains this substring")
    parser.add_argument(
        "--show-output",
        "-o",
        action="store_true",
        help="show expected and actual program stdout/stderr for each executed test",
    )
    args = parser.parse_args()

    cases = sorted(p for p in CASES_DIR.iterdir() if p.is_dir() and (p / "main.lace").exists())
    if args.filter:
        cases = [p for p in cases if args.filter in p.name]
    if not cases:
        print("no test cases found")
        return 1

    with tempfile.TemporaryDirectory(prefix="lace-tests-") as scratch:
        scratch_root = Path(scratch)
        compiler = args.compiler.resolve() if args.compiler else build_compiler(scratch_root)
        if not compiler.exists():
            print(f"compiler not found: {compiler}", file=sys.stderr)
            return 1

        failed = 0
        for case_dir in cases:
            (
                ok,
                message,
                actual_stdout,
                expected_stdout,
                actual_stderr,
                expected_stderr,
            ) = run_case(case_dir.name, case_dir, compiler, scratch_root)
            if ok:
                print(f"PASS {case_dir.name}")
            else:
                failed += 1
                print(f"FAIL {case_dir.name}")
            if args.show_output and actual_stdout is not None and expected_stdout is not None:
                if expected_stdout or actual_stdout:
                    print(f"  stdout expected: {expected_stdout.decode('utf-8', 'replace')!r}")
                    print(f"  stdout actual:   {actual_stdout.decode('utf-8', 'replace')!r}")
                if expected_stderr is not None or actual_stderr:
                    if expected_stderr is None:
                        print("  stderr expected: <none>")
                    else:
                        print(f"  stderr expected: {expected_stderr.decode('utf-8', 'replace')!r}")
                    print(f"  stderr actual:   {actual_stderr.decode('utf-8', 'replace')!r}")
            if not ok:
                print(message)

        print(f"\n{len(cases) - failed}/{len(cases)} tests passed")
        return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
