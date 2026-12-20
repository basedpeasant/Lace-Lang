# Lace

Lace is a statically typed systems programming language that compiles to C.

```
lace source (.lace) -> out.c (C99) -> cc -> native binary
```

The long-term goal is a **safe systems language** with Ada-like checking
(checked ranges, strong types, bounds checks, deterministic finalization) that
is **not** garbage collected and **does not** require Rust-style lifetime or
borrow-checking syntax. The compiler is written in itself and is bootstrapped
from a committed C seed (`bootstrap/lace.c`) with only a C compiler.

See `PLAN.md` for the prioritized work plan and the checklist of safety design
decisions. This file describes the overall design and current state.

## Priority order

1. **Close the bootstrap (done).** The Lace-written compiler compiles itself
   and reaches a byte-identical C fixed point (`scripts/bootstrap.sh`).
2. **Freeze the language surface** enough for the bootstrap and the generated C
   to stay stable.
3. **Implement the safety model** in the self-hosted compiler: first runtime
   checks and the `unchecked` boundary, then type-level data safety, then
   ownership/pools/finalization. All language work happens in Lace and
   `lace/*.lace`; the original Rust compiler is archived under
   `archive/rust/` for historical reference and is not used or extended.

## Language design

### Current surface (implemented or in progress)

- **Primitives:** `u8`-`u64`, `i8`-`i64`, `bool`, `void_ptr`, `string`.
- **Bindings:** `name: Type = value;` and inferred `name := value;`.
- **Declarations:** `Name: type struct { ... }`, choice types
  (`Name: type choice { A, B }`), and procedure declarations.
- **Procedures:** `name: proc(arg: T) -> R { ... }`; procedures without a
  return type return `void`. Generic procedures (unified/monomorphized) and
  trailing default arguments are implemented. Generic structs are
  monomorphized on demand: declare `Box: type struct[T] { value: T }`, use
  `b: Box[i32] = Box[i32]{ 42 }`, and instantiate with multiple parameters,
  nested generic arguments (`Pair[Box[i32], string]`), pointers/arrays/dynamic
  arrays of generic structs, recursive pointer fields (`next: *Node[T]`), and
  generic procedures returning/accepting generic structs. Explicit type
  arguments are required in type positions and literals (no `Box{...}`
  inference yet); generic choices are not supported.
  A final variadic parameter is written `args: ...`: the compiler synthesizes a
  choice type whose variants are the types passed at call sites plus the type
  names matched in the procedure body. `args[i]` / `array_size(args)` work in
  the body and match arms bind payloads by value (`i32`, `string`, struct name,
  ...). Supported variants are builtin scalar/string types and named custom
  types (not pointers/arrays yet); variadic procedures must have a body and are
  not generic/defaulted. `core.lace` provides Pascal-style `print(...)` and
  `println(...)` built on this: arguments are concatenated with no separator,
  integers/bools/strings are formatted by type, and unsupported custom types
  fail the generated-choice exhaustiveness check. Printing buffers each call
  in a `String_Builder` and writes once; `eprintln` is the stderr counterpart
  and `panic`/`assert` route there with the shared runtime-panic format.
  `printf`/`sprintf` were removed from safe builtins and generated preludes;
  C-varargs FFI is reachable only through `@extern`/`unchecked`. Tests,
  samples, and README examples use typed `print`/`println` output.
- **Control flow:** `if`/`else`, classic `for`, while-style `for`,
  `continue`/`break`, `return`, `match` over choice types (exhaustiveness is
  checked), and `defer <expr>;` (block-scoped LIFO cleanup, runs on normal
  block exit as well as `return`/`break`/`continue`; deferred expressions are
  evaluated at cleanup time).
- **Data:** fixed arrays `[N]T`, dynamic arrays `[+]T` (currently represented
  as pointer + library macros), structs, choice/tagged-union types, pointers
  `*T` (`&`, `.*`, null-checked field/deref access), and safe `new T` allocation
  (zero/default initialized; panics on allocation failure).
- **FFI and attributes:** `@extern proc(...)`, `@unchecked proc`, `@static`,
  `@const`. `@unchecked` marks a trusted procedure body with a safe signature.
  Raw `@extern` calls, manual allocation/deallocation, pointer
  casts/arithmetic/indexing, and direct choice union access require an
  `unchecked { ... }` block or an `@unchecked proc` body. Ordinary typed
  pointer dereference/field access/pointer-subject `match` and `new T`
  allocation are safe and use inline null/allocation checks. The compiler/core
  implementation still uses `@unchecked` procs for its raw-pointer/FFI
  internals.
- **Modules / imports:** user programs use `import foo;` (namespace
  `foo.symbol`), `import "relative/path.lace";` (relative to importing file,
  namespace = file stem), `import foo as f;` / path aliases, and selective
  `import foo: bar, baz;` (unqualified symbols; does not bind `foo`). Bare
  module lookup searches `-I DIR` options, then `LACE_PATH` entries, then
  default roots `.`, `lace`, `std`, `stdlib`, `lib`; `std/` at the repo root
  is the standard library directory. `core` is an implicit prelude (unqualified
  `print`, `println`, `String_Builder`, panic helpers, etc.). Imports are
  acyclic, load-once by normalized path, non-transitive, and symbols are
  mangled per module in C; core's exported `@extern` symbols keep their C
  names. No visibility modifiers yet. Legacy textual `include "file.lace";`
  remains for the compiler's own internal source modules and old-style files.
- **Source directives:** `#FILE`, `#LINE`.
- **Strings:** `string` is a struct `{ length: u32, ptr: *u8 }`. String
  literals support `.ptr`, `.length`, indexing, and `strcmp`.

### Target safety model (Phase A baseline implemented; later phases planned)

This is the Ada-inspired direction chosen for Lace; it avoids both tracing GC
and a Rust-style borrow checker. Phase A runtime checks, zero-init, typed
formatting, panic handling, and the `unchecked` boundary are implemented;
ranges, distinct/modular types, slices, non-null pointers, pools/finalization,
and contracts remain to be implemented.

- **Ranges and checked subtypes:** `Percent: type i32 range 0..100;` checked on
  assignment, arguments, returns, fields, and conversions.
- **Strong/distinct typing:** no implicit numeric widening/narrowing or mixing
  of distinct types (`Meters` vs `Seconds`); explicit checked conversions.
- **Modular types** for intentional wrapping arithmetic; ordinary arithmetic
  is checked for overflow, division/modulo by zero, and bad shift amounts.
- **Typed arrays and slices:** arrays carry bounds; `[]T` is a fat slice with
  checked indexing/slicing; no pointer arithmetic in safe code.
- **Access types / nullability:** target is non-null `*T` with explicit
  nullable form (`?*T` or `Option[*T]`). Transitional Phase A keeps `*T`
  nullable and inserts inline null checks on dereference/field access/pointer
  `match`; `new T` safely allocates zero/default-initialized storage and panics
  on OOM. Allocation/deallocation will move to pools/arenas, and safe
  references will obey scope/accessibility rules.
- **Deterministic memory management:** storage pools, `defer`, destructors and
  finalization at scope exit. Graphs/shared data use arenas with
  generation-checked handles (`Handle(T)`), or opt-in reference-counted
  `Rc`/`Weak` for acyclic sharing. No GC.
- **Discriminated choices:** `match` is exhaustive and traps via the panic
  runtime on invalid tags (including the uninitialized `_tag = -1` sentinel);
  direct `_tag`/payload access is confined to `unchecked`.
- **Contracts:** `requires`/`ensures` at the top of procedures, checked in
  development builds and optionally statically provable later (SPARK-like
  subset).
- **`unchecked` boundary:** unchecked raw pointer access (skipping null
  checks), pointer arithmetic/indexing, integer/pointer casts, direct choice
  union access, manual allocation/deallocation (`malloc`/`calloc`/`free`),
  inline FFI/varargs, and unchecked conversions live only in
  `unchecked { ... }` blocks or `@unchecked proc` declarations (safe signature,
  trusted body); `@extern` shims live there too. Typed pointer
  dereference/field access/pointer-subject `match` are safe with inline null
  checks, and `new T` is safe allocation. Safe code may panic but must not
  cause C undefined behavior.
- **Checked runtime behavior:** bounds/range/overflow/division/shift/cast and
  pointer null-dereference checks lower inline in generated C
  (macros/statement expressions with `__builtin_*_overflow`, operands evaluated
  once, constant folding) so the hot path has no helper call; failures call a
  shared cold runtime hook that prints to stderr with file/line and exits with
  code 101. Checks stay on by default; build profiles/sanitizer flags are
  deferred to Phase E build tooling.
- **Zero/default initialization:** locals, structs, and arrays are zero/default
  initialized deterministically; choice values use an invalid `_tag = -1`
  sentinel until assigned. No uninitialized-memory UB.
- **Typed formatting:** safe code uses typed `print`/`println`/`eprintln`
  (later `format`) instead of C format strings; `printf`/`sprintf` are removed
  from safe builtins and any C-varargs FFI is usable only through
  `@extern`/`@unchecked` wrappers in `core`.

## Compiler architecture

```
lace/        Lace-written self-hosted compiler (primary target)
bootstrap/   Committed C seed (lace.c) generated by the fixed-point compiler
scripts/     bootstrap.sh — verifies self-hosting fixed point with cc
tests/       run.py program-level regression tests and cases/
samples/     Example Lace programs
archive/rust/ Historical frozen Rust reference compiler (unused; never built)
```

- **`archive/rust/src/` (historical Rust compiler, frozen):** `main.rs` orchestrates reading a file,
  tokenizing (`tokenize.rs`), parsing/type analysis (`ast.rs`), and C code
  generation (`codegen.rs`). Uses only the Rust standard library and invokes
  the system C compiler.
- **`std/` (standard library):** user modules discovered by bare imports
  (e.g. `import math;` → `std/math.lace`).
- **`lace/` (self-hosted compiler):** `main.lace` includes `core.lace`,
  `tokenize.lace`, `ast.lace`, `modules.lace`, `static_analysis.lace`,
  `codegen.lace`, and `error.lace`. `modules.lace` loads/rewrites/concatenates
  the import graph for user programs while `include` remains the internal
  compiler-module concatenation mechanism.
  `core.lace` contains libc `@extern` FFI bindings, memory/string helpers,
  dynamic-array helpers, diagnostics support, typed `print`/`println`/`eprintln`,
  and panic/assert utilities. Its helper bodies are `@unchecked` trusted
  implementations; raw externs are not callable from safe code. `memory.lace`
  is a work-in-progress allocator. `error.lace` renders source diagnostics, and
  `hash.lace` provides hashing helpers.
- **Generated C:** C99 compiled with `-fno-builtin`; procedure `main` becomes
  `_lace_main` and the compiler emits type definitions, prototypes, procedure
  bodies, the dynamic-array runtime macros, and a C `main` wrapper into
  `out.c`.
- **Bootstrap seed:** `bootstrap/lace.c` is the current compiler's generated C.
  After editing `lace/*.lace`, run `./scripts/bootstrap.sh --update` to refresh
  it; `scripts/bootstrap.sh` verifies stage2/stage3 generated C are identical
  and match the seed.
- **Self-hosting rule:** language features needed by `lace/*.lace` are the only
  features that block the bootstrap (notably complete `match`/choice handling,
  dynamic-array codegen, struct/pointer codegen, and generic/default-argument
  support used by the compiler source).

## Build, compile, and test

The compiler CLI is `lace [-o OUTPUT] [-I DIR]... FILE.lace` (`LACE_PATH` can
also add colon-separated module search directories). Default output names are
`out.c` and `out`; `-o name` writes `name.c` and compiles `name`.

```sh
# Verify the self-hosting fixed point using only cc:
./scripts/bootstrap.sh

# Refresh bootstrap/lace.c after changing lace/*.lace:
./scripts/bootstrap.sh --update

# Run program regression tests (builds the compiler from bootstrap/lace.c):
python3 tests/run.py

# Compile and run a sample manually:
cc -std=c99 -fno-builtin bootstrap/lace.c -o /tmp/lace-compiler
/tmp/lace-compiler samples/fib.lace    # writes out.c and compiles ./out
./out
```

Notes:

- The original Rust compiler is archived in `archive/rust/` (`src/`,
  `Cargo.toml`, `Cargo.lock`) and is NOT required for bootstrap or tests. Do not
  build or add features there; modify `lace/*.lace`.
- Compiler debug output is gated by `DEBUG_MODE` in `lace/main.lace` (currently
  `false`). Keep generated code free of debug noise.
- Test cases live in `tests/cases/<name>/` with `main.lace`, `expected.stdout`,
  optional `expected.stderr`, and optional `expected.exit`; a case with
  `expect_compile_error.txt` expects
  compilation to fail and the compiler output to contain that text. The runner
  copies `lace/core.lace` into each test's temp directory so cases can
  `core.lace` with the test case; test cases can have subdirectories for
  module files (`std/`, `lib/`) and omit any include because `core` is an
  implicit prelude. Optional `compiler_args.txt` passes CLI flags/arguments to
  the compiler and `binary_name.txt` names the expected output binary (for
  testing `-o`/`-I`). Use `python3 tests/run.py --show-output` (or `-o`) to
  print expected vs actual program stdout for each executed case.
- `samples/` contains standalone example programs (they rely on implicit
  `core` and resolve modules from the repo root).

## Code style and conventions

- **Files:** one concept per file; compiler modules mirror the pipeline
  (`tokenize`, `ast`, `static_analysis`, `codegen`, `error`).
- **Naming:** types `PascalCase`; procedures, variables, and fields
  `snake_case`; constants `UPPER_CASE`.
- **Declarations:** prefer explicit `name: Type = value;` in compiler code
  where types matter; `:=` for obvious inference.
- **Structs:** comma-separated fields inside `type struct { ... }`.
- **Choice types:** declare each variant payload as a named struct type
  (e.g. `Type_Builtin`) and list those types in `type choice { ... }`.
- **Comments:** `//` for normal comments; preserve explanatory layout
  comments in generated C only where useful. TODO comments should name the
  missing behavior.
- **Errors:** compiler diagnostics go through `error.lace`/`compile_error`
  where possible; panics are for unreachable/compiler bugs.
- **Includes/imports:** compiler modules are textually included from
  `lace/main.lace`; user programs use `import` and get `core` implicitly.

## Current limitations and known gaps

- The compiler self-hosts and reaches a byte-identical fixed point, but the
  language surface is still small (no slices `[]T`, no visibility modifiers,
  generic choices unsupported, generic type arguments must be explicit;
  omitted struct fields are default-initialized; fixed-array struct fields are
  still a codegen limitation).
- Phase A safety is implemented: checked integer arithmetic/division/shifts,
  checked integer casts, fixed/dynamic bounds checks, recursive zero/default
  initialization with choice `_tag = -1` sentinel traps, typed formatting,
  safe null-checked pointer dereference/field access/pointer-subject `match`,
  safe `new T` allocation, and the `unchecked` boundary. Still missing:
  ranges/distinct/modular types, slices, non-null/nullable pointer type split,
  pools/finalization, contracts, and definite-init diagnostics for non-zeroable
  types. Implicit numeric conversions and C's fixed-width type model remain for
  Phase B; compiler/core bodies themselves are largely trusted `@unchecked`
  code for now.
- Dynamic arrays `[+]T` are pointer + C runtime macros (`array_append` /
  `array_insert` accept rvalue expressions via a `__typeof__` temporary).
- String literals decode C-style escapes (`\n`, `\t`, `\r`, `\0`, `\\`, `\'`,
  `\"`) in the tokenizer; `.length` and byte indexing use decoded bytes.
- Unary minus / negative numeric literals are supported.
- Choice initialization compiles to C compound literals with explicit `_tag`;
  source-level choice construction checks are basic.
- Variadic generated choices are collected during a two-pass static analysis
  (non-variadic bodies first, then variadic bodies). Calls to a variadic
  procedure from inside another variadic procedure are not covered by an
  exhaustiveness re-check yet, and extra match arms in a variadic body add
  variants even if no call site passes that type.
- Fixed arrays without an initializer are emitted as `{0}`; variable-length
  array initializers are not supported.
