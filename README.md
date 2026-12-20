# lace — a self-hosting compiler

**lace** is a statically-typed systems language that compiles to C99. The compiler is written in lace and reaches a self-hosting fixed point: compiling `src/main.lace` with the previous compiler produces a compiler whose generated C is byte-identical to the next generation.

```
lace source (.lace) -> out.c (C99) -> cc -> native binary
```

The long-term goal is a safe systems language with Ada-like checking (ranges, strong types, bounds checks, deterministic finalization) without a garbage collector or Rust-style lifetime syntax. The language is named after Ada Lovelace.

## Features

- **Self-hosting.** The compiler in `src/` compiles itself. A committed C seed (`bootstrap/lace.c`) is built with `cc`; no Rust compiler is needed for building or testing.
- **Minimal dependencies.** The generated C targets C99 with `-fno-builtin`; tests use only Python's standard library.
- **Full pipeline.** Hand-written lexer, recursive-descent parser with precedence climbing, static analysis / type inference, exhaustive `match` checking, module/import loader, and C code generation.
- **Type system:** primitives, pointers, fixed/dynamic arrays, structs, choice types (tagged unions), generic procedures and generic structs, default arguments, and short variable declarations with type inference.
- **Codegen to C.** Compiles to readable C99 with FFI support via `@extern`.
- **Phase A/A.5 safety baseline.** Inline checked integer arithmetic/division/shifts and integer casts, bounds checks for fixed/dynamic arrays, recursive zero/default initialization, invalid choice-tag traps on `match`, typed `print`/`println`/`eprintln`, a shared stderr panic runtime (exit code 101), unified safe `*T` access values (`&x` scope-checked borrows, `new T` zero/default-initialized heap or arena handles, checked deref/field/match, safe generation-checked `release`, lexical `arena` blocks for bulk temporary lifetimes), and an explicit `unchecked { ... }` / `@unchecked proc` boundary with `raw_ptr[T]` for raw pointer operations, FFI, manual allocation/deallocation, and choice union access.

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
    e: i32 = d.*;      // safe pointer dereference with inline null check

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

Extern FFI (`@extern` declarations use `raw_ptr[T]` and are callable only from
`unchecked` blocks or `@unchecked` procedure bodies; `core.lace` wraps its
libc bindings this way):

```c
write:  @extern proc(fd: i32, buf: raw_ptr[u8], count: i32) -> i32;
exit:   @extern proc(code: i32);
calloc: @extern proc(n: u64, size: u64) -> void_ptr;

raw_write: @unchecked proc(fd: i32, buf: raw_ptr[u8], count: i32) -> i32 {
    return write(fd, buf, count);
}
```

Safe pointer usage:

```c
Node: type struct {
    value: i32,
    next: *Node
}

main: proc() {
    head: *Node = new Node;     // heap handle, zero/default-initialized
    head.value = 42;
    head.next = 0;              // nil safe access value

    println(head.value);        // checked handle access

    release(head);              // safe; stale copies and double release panic

    arena scratch {
        p: *Node = new Node;    // allocated in arena scratch
        p.value = 7;
        println(p.value);
    }                           // arena released; escaped handles panic
}
```

## Samples

The `samples/` directory contains runnable programs covering the language:

- `fib.lace` — recursion and printing
- `arr.lace`, `dynamic_arrays.lace` — fixed/dynamic arrays and structs
- `linked_list.lace` — safe `*Node` handles, `new`, `release`, linked traversal
- `ast_arena.lace` — expression AST with heterogeneous objects allocated in an `arena` block
- `borrow_swap.lace` — checked `*i32` borrows through `&x`, `p.*`
- `bubble_sort.lace` — bounds-checked dynamic array sorting

```sh
./lace -o /tmp/example samples/ast_arena.lace && /tmp/example
```

## Project layout

```
src/        Lace compiler written in Lace (primary target)
bootstrap/  Committed C seed (lace.c) for bootstrapping with only a C compiler
scripts/    bootstrap.sh — verifies the compiler self-hosting fixed point
tests/      run.py program-level regression tests and cases/
std/        Standard library modules discovered by bare imports
samples/    Example Lace programs
archive/    Historical frozen Rust reference compiler (not used; never built)
```

## Build, bootstrap, and test

```sh
# Build the compiler in the repository root:
# (uses the committed bootstrap/lace.c C seed; requires only cc)
make
# -> ./lace

# Verify the self-hosted fixed point using only cc:
# bootstrap/lace.c -> seed -> stage1 -> stage2 -> stage3, assert stage2.c == stage3.c
make bootstrap
# or: ./scripts/bootstrap.sh

# Refresh the committed seed after editing src/*.lace
make bootstrap-update

# Run the regression suite through the freshly built compiler
make test

# Remove build outputs (./lace, out, out.c)
make clean

# After changing src/*.lace, refresh the committed C seed:
./scripts/bootstrap.sh --update

# Run program-level regression tests (builds the compiler from bootstrap/lace.c)
python3 tests/run.py
python3 tests/run.py --show-output   # also show expected vs actual program stdout

# Compile and run a sample by hand with the root compiler:
./lace samples/fib.lace          # writes out.c and ./out
./out
./lace -o /tmp/app samples/ast_arena.lace  # writes /tmp/app.c and /tmp/app
/tmp/app
```

## Status

The compiler is **self-hosting**: `scripts/bootstrap.sh` verifies that stage 2 and stage 3 generated C are byte-identical. The original Rust compiler is archived under `archive/rust/` for historical reference; it is not used and should not be built or extended.

Phase A/A.5 of the Ada-inspired safety model is implemented in the self-hosted compiler: checked integer arithmetic, division/modulo/shift and integer casts; fixed/dynamic array bounds checks and compile-time constant checks/folding; recursive zero/default initialization with invalid choice-tag traps; typed formatting; a shared stderr panic runtime with exit code 101; unified safe `*T` access values (runtime scope-checked borrows from `&x`, zero/default-initialized `new T` heap handles with generations, checked deref/field/pointer-subject `match`, safe `release`, and lexical `arena` blocks for ambient bulk allocation/release inherited by called functions); `raw_ptr[T]` raw pointers for `unchecked`/FFI; and the `unchecked` boundary for raw pointer operations, pointer arithmetic/indexing/casts, direct choice union access, manual allocation/deallocation, and `@extern` FFI. Compiler/core implementation code uses `raw_ptr[T]` and trusted `@unchecked` internals. Ranges, strong/distinct/modular types, slices, non-null/nullable pointer split, first-class explicit `Arena` values/typed `Pool[T]`, finalization, contracts, and pointer representation compaction remain planned in `PLAN.md`.

### Language features

| feature | status |
|---------|--------|
| primitives (`u8`–`u64`, `i8`–`i64`, `bool`, `void_ptr`, `string`) | done |
| pointers (`*T` safe access value: borrow/heap/arena handles, `&`, `.*`, `new T`, `release`, `arena` blocks; `raw_ptr[T]` for unchecked/FFI) | done (Phase A/A.5) |
| fixed arrays (`[N]T`), dynamic arrays (`[+]T`) | done (dynamic arrays via C runtime macros) |
| structs | done |
| choice types (tagged unions) | done |
| exhaustive `match` | done |
| generic procedures, default arguments | done for the bootstrap subset |
| variadic procedures (`args: ...` → generated choice, by-value `match`) and Pascal-style `print`/`println`/`eprintln` | done |
| `if`/`else`, classic and while-style `for`, `continue`/`break` | done |
| `defer` (LIFO cleanup on block exit/return/break/continue) | done |
| type inference (`x := expr`) | done |
| `@extern` FFI, `@unchecked proc`, `unchecked { ... }` boundary, `raw_ptr[T]`, safe `new T`/`release`, borrow scopes, `arena` blocks, `@static`, `@const` | done (Phase A/A.5) |
| checked arithmetic, division/modulo/shifts, integer casts, bounds checks, panic exit 101 | done (Phase A) |
| recursive zero/default init, choice `_tag = -1` sentinel traps, typed `eprintln` | done (Phase A) |
| `import` modules (namespace, relative path, selective, aliases, `-I`/`LACE_PATH`, implicit `core`) | done |
| `#FILE`, `#LINE` (legacy internal `include`) | done |
| slices (`[]T`) | planned |
| generic structs (monomorphized, nested, pointers/arrays/dynamic arrays) | done |
