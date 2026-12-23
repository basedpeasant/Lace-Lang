#!/usr/bin/env bash
# Verify the self-hosted Lace compiler bootstrap fixed point using only a C
# compiler and the committed bootstrap/lace.c seed.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK="$(mktemp -d "${TMPDIR:-/tmp}/lace-bootstrap.XXXXXX")"
trap 'rm -rf "$WORK"' EXIT

CC="${CC:-cc}"
UPDATE=0
if [[ "${1:-}" == "--update" ]]; then
    UPDATE=1
fi

echo "[bootstrap] compiling seed from bootstrap/lace.c"
if ! "$CC" -std=c99 -fno-builtin -g "$ROOT/bootstrap/lace.c" -o "$WORK/seed" 2> "$WORK/seed-cc.log"; then
    cat "$WORK/seed-cc.log" >&2
    exit 1
fi

compile_stage() {
    local compiler="$1"
    local name="$2"
    mkdir -p "$WORK/$name"
    # Compile via a stable relative path so #FILE strings embedded in runtime
    # checks do not bake this machine's absolute checkout path into bootstrap/lace.c.
    ln -s "$ROOT/src" "$WORK/$name/src"
    if ! (cd "$WORK/$name" && "$compiler" src/main.lace > compiler.log 2>&1); then
        echo "[bootstrap] $name failed to compile:" >&2
        tail -40 "$WORK/$name/compiler.log" >&2
        exit 1
    fi
    if [[ ! -x "$WORK/$name/out" || ! -f "$WORK/$name/out.c" ]]; then
        echo "[bootstrap] $name did not produce out and out.c" >&2
        tail -40 "$WORK/$name/compiler.log" >&2
        exit 1
    fi
    cp "$WORK/$name/out" "$WORK/$name.compiler"
    cp "$WORK/$name/out.c" "$WORK/$name.c"
}

echo "[bootstrap] seed -> stage1"
compile_stage "$WORK/seed" stage1

echo "[bootstrap] stage1 -> stage2"
compile_stage "$WORK/stage1.compiler" stage2

echo "[bootstrap] stage2 -> stage3"
compile_stage "$WORK/stage2.compiler" stage3

if ! cmp -s "$WORK/stage2.c" "$WORK/stage3.c"; then
    echo "[bootstrap] FAILED: stage2 and stage3 generated C differ" >&2
    diff -u "$WORK/stage2.c" "$WORK/stage3.c" | head -80 >&2 || true
    exit 1
fi

echo "[bootstrap] fixed point reached (stage2.c == stage3.c)"

if ! cmp -s "$ROOT/bootstrap/lace.c" "$WORK/stage2.c"; then
    if [[ "$UPDATE" == "1" ]]; then
        cp "$WORK/stage2.c" "$ROOT/bootstrap/lace.c"
        echo "[bootstrap] updated bootstrap/lace.c from stage2 output"
    else
        echo "[bootstrap] FAILED: bootstrap/lace.c is stale" >&2
        echo "[bootstrap] rerun with --update to refresh it from the current source" >&2
        exit 1
    fi
else
    echo "[bootstrap] bootstrap/lace.c matches stage2 output"
fi
