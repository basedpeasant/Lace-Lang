# lace — a self-hosting compiler

**lace** is a statically-typed systems language that compiles to C99. The compiler is written in lace and reaches a self-hosting fixed point: compiling `lace/main.lace` with the previous compiler produces a compiler whose generated C is byte-identical to the next generation.

```
lace source (.lace) -> out.c (C99) -> cc -> native binary
```

The long-term goal is a safe systems language with Ada-like checking (ranges, strong types, bounds checks, deterministic finalization) without a garbage collector or Rust-style lifetime syntax. The language is named after Ada Lovelace.

## Features

- **Self-hosting.** The compiler in `lace/` compiles itself. A committed C seed (`bootstrap/lace.c`) is built with `cc`; no Rust compiler is needed for building or testing.
- **Minimal dependencies.** The generated C targets C99 with `-fno-builtin`; tests use only Python's standard library.
- **Full pipeline.** Hand-written lexer, recursive-descent parser with precedence climbing, static analysis / type inference, exhaustive `match` checking, module/import loader, and C code generation.
- **Type system:** primitives, pointers, fixed/dynamic arrays, structs, choice types (tagged unions), generic procedures and generic structs, default arguments, and short variable declarations with type inference.
- **Codegen to C.** Compiles to readable C99 with FFI support via `@extern`.

## Examples

Fibonacci:

```c
fib: proc(n: i32) -> i32 {
    if n == 0 {
        return 0;
    } else if n == 1 {
        return 1;
    } else {
        return fib(n - 1) + fib(n - 2);
    }
}

main: proc() {
    println("fib(5) = ", fib(5));
}
```

Structs, pointers, and type inference:

```c
Vec2: type struct {
    x: i32,
    y: i32,
}

main: proc() {
    pos: Vec2 = Vec2{34, 35};

    a: i32 = 69;
    d := &a;           // *i32, inferred
    e: i32 = d.*;      // pointer dereference

    msg := "hello\n";
    println(msg);      // strings are {length, ptr}
}
```

Choice types (tagged unions) with `match`:

```c
Type_Builtin: type struct {
    kind: u8,
}
Type_Pointer: type struct {
    inner: *Type,
}
Type: type choice {
    Type_Builtin,
    Type_Pointer,
}

print_type: proc(t: *Type) {
    match t_ := t {
        Type_Builtin => {
            println("builtin");
        },
        Type_Pointer => {
            println("pointer");
        }
    }
}
```

Extern FFI:

```c
write:  @extern proc(fd: i32, buf: *u8, count: i32) -> i32;
exit:   @extern proc(code: i32);
calloc: @extern proc(n: u64, size: u64) -> void_ptr;
```

## Project layout

```
lace/       Lace compiler written in Lace (primary target)
bootstrap/  Committed C seed (lace.c) for bootstrapping with only a C compiler
scripts/    bootstrap.sh — verifies the compiler self-hosting fixed point
tests/      run.py program-level regression tests and cases/
std/        Standard library modules discovered by bare imports
samples/    Example Lace programs
archive/    Historical frozen Rust reference compiler (not used; never built)
```

## Build, bootstrap, and test

```sh
# Verify the self-hosted fixed point using only cc:
# bootstrap/lace.c -> seed -> stage1 -> stage2 -> stage3, assert stage2.c == stage3.c
./scripts/bootstrap.sh

# After changing lace/*.lace, refresh the committed C seed:
./scripts/bootstrap.sh --update

# Run program-level regression tests (builds the compiler from bootstrap/lace.c)
python3 tests/run.py
python3 tests/run.py --show-output   # also show expected vs actual program stdout

# Compile and run a sample by hand:
cc -std=c99 -fno-builtin bootstrap/lace.c -o /tmp/lace-compiler
/tmp/lace-compiler samples/fib.lace          # writes out.c and ./out
/tmp/lace-compiler -o build/app samples/fib.lace  # writes build/app.c and build/app
./out
```

## Status

The compiler is **self-hosting**: `scripts/bootstrap.sh` verifies that stage 2 and stage 3 generated C are byte-identical. The original Rust compiler is archived under `archive/rust/` for historical reference; it is not used and should not be built or extended.

The Ada-inspired safety model (checked ranges, strong types, bounds checks, `unsafe` boundaries, pools/finalization, contracts) is designed in `PLAN.md` / `AGENTS.md` but **not yet implemented**. Generated C still has C's unsafe behavior: unchecked array indexing, implicit numeric conversions, raw pointer dereferences, and unchecked arithmetic.

### Language features

| feature | status |
|---------|--------|
| primitives (`u8`–`u64`, `i8`–`i64`, `bool`, `void_ptr`, `string`) | done |
| pointers (`*T`, `&`, `.*`) | done |
| fixed arrays (`[N]T`), dynamic arrays (`[+]T`) | done (dynamic arrays via C runtime macros) |
| structs | done |
| choice types (tagged unions) | done |
| exhaustive `match` | done |
| generic procedures, default arguments | done for the bootstrap subset |
| variadic procedures (`args: ...` → generated choice, by-value `match`) and Pascal-style `print`/`println` | done |
| `if`/`else`, classic and while-style `for`, `continue`/`break` | done |
| `defer` (LIFO cleanup on block exit/return/break/continue) | done |
| type inference (`x := expr`) | done |
| `@extern` FFI, `@static`, `@const` | done |
| `import` modules (namespace, relative path, selective, aliases, `-I`/`LACE_PATH`, implicit `core`) | done |
| `#FILE`, `#LINE` (legacy internal `include`) | done |
| slices (`[]T`) | planned |
| generic structs (monomorphized, nested, pointers/arrays/dynamic arrays) | done |
