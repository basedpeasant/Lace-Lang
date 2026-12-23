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
PRELUDE = ROOT / "src" / "prelude.lace"
RUNTIME = ROOT / "src" / "runtime.lace"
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
            "expect_source_contains.txt",
            "expect_source_not_contains.txt",
            "expected_compiler_exit.txt",
            "expected_compiler_stderr.txt",
            "expected_compiler_stdout.txt",
            "compiler_env.txt",
            "expect_compiler_stderr_contains.txt",
            "expect_compiler_stderr_not_contains.txt",
            "expect_c_file.txt",
            "expect_files_absent.txt",
            "repo_source.txt",
        )
        for item in case_dir.iterdir():
            if item.is_file() and item.name not in skip_files:
                shutil.copy2(item, workdir / item.name)
            elif item.is_dir():
                shutil.copytree(item, workdir / item.name)
        if RUNTIME.exists() and not (workdir / "runtime.lace").exists():
            shutil.copy2(RUNTIME, workdir / "runtime.lace")
        if PRELUDE.exists() and not (workdir / "prelude.lace").exists():
            shutil.copy2(PRELUDE, workdir / "prelude.lace")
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

        repo_src_path = case_dir / "repo_source.txt"
        if repo_src_path.exists():
            src_rel = repo_src_path.read_text().strip()
            shutil.copy2(ROOT / src_rel, workdir / "main.lace")

        args_path = case_dir / "compiler_args.txt"
        compiler_args = shlex.split(args_path.read_text()) if args_path.exists() else ["main.lace"]
        bin_name_path = case_dir / "binary_name.txt"
        binary_name = bin_name_path.read_text().strip() if bin_name_path.exists() else "out"

        comp_env = None
        env_path = case_dir / "compiler_env.txt"
        if env_path.exists():
            comp_env = os.environ.copy()
            for line in env_path.read_text().splitlines():
                line = line.strip()
                if line and not line.startswith("#") and "=" in line:
                    k, v = line.split("=", 1)
                    comp_env[k.strip()] = v.strip()
        try:
            comp = subprocess.run(
                [str(compiler)] + compiler_args,
                cwd=workdir,
                capture_output=True,
                text=True,
                timeout=COMPILE_TIMEOUT,
                env=comp_env,
            )
        except subprocess.TimeoutExpired:
            return False, "compiler timed out", None, None, None, None

        def check_compiler_diagnostics():
            cout_exact = case_dir / "expected_compiler_stdout.txt"
            if cout_exact.exists():
                want_out = cout_exact.read_text()
                if comp.stdout != want_out:
                    return f"compiler stdout mismatch: expected {want_out!r}, got {comp.stdout!r}"
            exit_file = case_dir / "expected_compiler_exit.txt"
            if exit_file.exists():
                want_rc = int(exit_file.read_text().strip())
                if comp.returncode != want_rc:
                    return f"compiler exit code mismatch: expected {want_rc}, got {comp.returncode}\nstderr:\n{comp.stderr[-1500:]}"
            cerr_exact = case_dir / "expected_compiler_stderr.txt"
            if cerr_exact.exists():
                want = cerr_exact.read_text()
                if comp.stderr != want:
                    diff = "".join(
                        difflib.unified_diff(
                            want.splitlines(keepends=True),
                            comp.stderr.splitlines(keepends=True),
                            fromfile="expected_compiler.stderr",
                            tofile="actual_compiler.stderr",
                        )
                    )
                    return f"compiler stderr mismatch:\n{diff}"
            for fname, should_contain in (
                ("expect_compiler_stderr_contains.txt", True),
                ("expect_compiler_stderr_not_contains.txt", False),
            ):
                fpath = case_dir / fname
                if fpath.exists():
                    for needle in [l for l in fpath.read_text().splitlines() if l.strip()]:
                        present = needle in comp.stderr
                        if present != should_contain:
                            verb = "contain" if should_contain else "not contain"
                            return f"compiler stderr did not match check (expected to {verb} {needle!r}):\n{comp.stderr[-1500:]}"
            return ""

        diag_fail = check_compiler_diagnostics()
        if diag_fail:
            return False, diag_fail, None, None, None, None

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

        source_checks = (
            (case_dir / "expect_source_contains.txt", True),
            (case_dir / "expect_source_not_contains.txt", False),
        )
        generated_c = workdir / f"{binary_name}.c"
        has_source_expectations = any(path.exists() for path, _ in source_checks)
        if has_source_expectations:
            if not generated_c.exists():
                return False, f"compiler succeeded but produced no {generated_c.name}", None, None, None, None
            c_source = generated_c.read_text(errors="replace")
            for path, should_contain in source_checks:
                if not path.exists():
                    continue
                for needle in [line for line in path.read_text().splitlines() if line]:
                    present = needle in c_source
                    if present != should_contain:
                        verb = "contain" if should_contain else "not contain"
                        return False, f"generated C did {'' if present else 'not '}contain expected substring; expected to {verb}: {needle!r}", None, None, None, None

        absent_file = case_dir / "expect_files_absent.txt"
        if absent_file.exists():
            for rel in [l.strip() for l in absent_file.read_text().splitlines() if l.strip()]:
                if (workdir / rel).exists():
                    return False, f"expected file to be absent but exists: {rel}", None, None, None, None

        c_file_path = case_dir / "expect_c_file.txt"
        if c_file_path.exists():
            want_c = workdir / c_file_path.read_text().strip()
            if not want_c.exists():
                return False, f"expected generated C file missing: {want_c.name}", None, None, None, None
            if "--emit-c" in compiler_args and binary.exists():
                return False, "unexpected binary produced under --emit-c", None, None, None, None
            return True, "", None, None, None, None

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

    cases = sorted(
        p for p in CASES_DIR.iterdir()
        if p.is_dir() and ((p / "main.lace").exists() or (p / "repo_source.txt").exists())
    )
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
