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
   `src/*.lace`; the original Rust compiler is archived under
   `archive/rust/` for historical reference and is not used or extended.

## Language design

### Current surface (implemented or in progress)

- **Primitives:** `u8`-`u64`, `i8`-`i64`, `bool`, `void_ptr`, `string`.
- **Bindings:** `name: Type = value` and inferred `name := value`.
- **Declarations:** `Name: type struct { ... }`, choice types
  (`Name: type choice { A, B }`), and procedure declarations.
- **Statements and semicolons:** Go-style automatic semicolon insertion makes
  semicolons optional at newlines, EOF, and before closing delimiters after
  identifiers, literals, `return`/`break`/`continue`, postfix `.*`, and closing
  delimiters.
  Semicolon-free code is the preferred style. Explicit semicolons remain valid
  and are still required between same-line statements and in classic `for`
  headers; keep `} else {` on one line. Multiline parameter/argument and
  literal lists accept trailing commas.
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
  not generic/defaulted. `prelude.lace` provides Pascal-style `print(...)` and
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
  evaluated at cleanup time). Statement-level `_ = <expr>` evaluates `<expr>`
  for side effects and discards its result (creates no binding and suppresses
  unused-result warnings); `_` is not a value and cannot be declared with `:=`.
- **Result discard warnings:** a procedure returning a non-`void` value that
  is called as a bare statement without using its result warns on stderr
  (`Compile warning: result of call ... is not used; use '_ = ...' to discard
  it explicitly`); warnings never fail compilation. The caller's only opt-out
  is explicit: write `_ = call(...)` to discard on purpose (there is no
  per-function opt-in or opt-out attribute). Void-returning procs, compiler
  builtins, `@extern` procs, call sites inside the `core` prelude/runtime
  (never spammed on prelude internals), and calls inside `unchecked` blocks or
  `@unchecked` procedure bodies never trigger this warning.
- **Data:** fixed arrays `[N]T`, slices `[]T`, owning growable vectors
  `Vec[T]` (`[+]T` is sugar), structs, choice/tagged-union types, safe access
  values `*T`, and `raw_ptr[T]` raw/FFI pointers. `Vec[T]` is an opaque handle
  (`{id, generation}`) into a runtime descriptor table owned by the active
  arena or heap: copies alias one descriptor, append/insert/realloc update the
  shared descriptor, and `vec_free`/`array_free` invalidates all copies and
  bumps generations so stale access/double-free panics instead of UAF.
  `vec_new`, `vec_append`, `vec_insert`, `vec_size`, `vec_resize`,
  `vec_type_size`, and `vec_free` have legacy `array_*` aliases. `*T` is an opaque nullable
  access value: `&x` is a non-escaping borrow checked at compile time (plain C
  pointer when proven, scope-checked handle fallback otherwise), `new T` creates a
  zero/default-initialized heap handle (or arena handle inside `arena`), field/
  deref/pointer-subject `match`/nil checks are checked, and `release(h)`
  invalidates heap handles with generation checks (stale/double/borrow/arena
  release panic). Arenas are first-class `Arena` values: `arena_new()` creates
  one, `with arena a { ... }` activates it without owning/releasing it,
  `release(a)` releases it (active/double/stale release panic), and a named
  `arena scratch { ... }` block binds `scratch` as an `Arena` value and
  releases it on exit. Scoped typed pools are written `nodes: Pool[Node] { ... }`
  with no leading keyword: `new Node` uses an active matching pool (otherwise
  an active arena, otherwise heap), `release(h)` recycles one pool slot with a
  bumped generation, and block exit releases the pool/invalidates escaped
  handles. `[]T` is a non-escaping fat slice over fixed arrays, `Vec[T]`, or
  other slices: `x[start:end]`, `x[:]`, `x[start:]`, `x[:end]`, and
  `slice(x[, start[, end]])` create views with `.length` and bounds-checked
  `s[i]` reads/writes. Proven slices lower to `__lace_slice { void* data;
  unsigned long long length; }` (no scope tokens or owner tables), while
  `borrow_analysis.lace` statically rejects returning local-backed slices,
  escaping owner scopes, or mutating/freeing a Vec while a slice loan on it is
  live (liveness-aware). Opt-in runtime owner-checked views can escape and
  are not registered as static loans: `Checked_Ref[T]` (built only via
  `checked_ref(owner, owner.field)` on a direct field of a `*T` handle
  variable; accessors `checked_ref_is_valid`, `checked_ref_get`,
  `checked_ref_try_get(r, &out)`) checks the saved owner handle generation on
  every read, and `Vec_View[T]` (`vec_view(v, start, end)` positional view;
  `vec_view_size`, `vec_view_is_valid`, `vec_view_get`,
  `vec_view_try_get(v, i, &out)`) resolves through the live Vec descriptor so
  append/realloc stays safe and free/arena-exit/shrink invalidates. Their
  direct literals and `_`-prefixed internals are gated to `unchecked`.
  `raw_ptr[T]` is a raw `T*` for `unchecked`/FFI.
- **Definite initialization:** non-zeroable types (`Arena` and aggregates
  containing one) are checked flow-sensitively before use; branch/return/match
  paths merge, loops stay conservative, missing non-zeroable struct/array
  fields and zero/`new` initialization are rejected, and deferred expressions
  are checked at registration.
- **FFI and attributes:** `@extern proc(...)`, `@unchecked proc`, `@static`,
  `@const`. `@unchecked` marks a trusted procedure body with a safe signature.
  `raw_ptr[T]` raw operations/deref/arithmetic/indexing/casts, raw `@extern`
  calls, manual allocation/deallocation, and direct choice union access require
  an `unchecked { ... }` block or an `@unchecked proc` body. Safe `*T` access,
  `new T`, `release`, `&x` borrows, and `arena` blocks need no `unchecked`.
  The safe core and the compiler's string/vector/builder/lexer paths use the
  checked layer; the remaining `raw_ptr[T]`/trusted `@unchecked` code is the
  small core FFI/runtime bridge and the compiler's AST/state graph nodes
  (awaiting broader ownership/migration work).
- **Modules / imports:** user programs use `import foo;` (namespace
  `foo.symbol`), `import "relative/path.lace";` (relative to importing file,
  namespace = file stem), `import foo as f;` / path aliases, and selective
  `import foo: bar, baz;` (unqualified symbols; does not bind `foo`). Bare
  module lookup searches `-I DIR` options, then `LACE_PATH` entries, then
  default roots `.`, `src`, `std`, `stdlib`, `lib`; `std/` at the repo root
  is the standard library directory. `core` is an implicit prelude (unqualified
  `print`, `println`, `String_Builder`, panic helpers, etc.). Imports are
  acyclic, load-once by normalized path, non-transitive, and symbols are
  mangled per module in C; core's exported `@extern` symbols keep their C
  names. No visibility modifiers yet. Legacy textual `include "file.lace";`
  remains for the compiler's own internal source modules and old-style files.
- **Source directives:** `#FILE`, `#LINE`.
- **Strings:** safe `string` is an immutable byte sequence. Dynamic strings
  are generation-checked runtime descriptors owned by the active arena or
  heap: `string_from_bytes(Vec[u8])` creates a checked immutable copy,
  `string_to_bytes` copies back to a mutable `Vec[u8]`, and `string_free`
  invalidates all copies (literals and legacy static/core strings remain
  immortal). Safe code uses `.length`, bounds-checked byte indexing `s[i]`, and
  copying/slicing/concatenation helpers (`string_copy`, `string_slice`,
  `string_concat`, `string_equal`, `string_starts_with`); `.ptr` access and
  direct `string{ ... }` construction are confined to `unchecked`. The safe
  core layer is split into `src/runtime.lace` (small trusted FFI/OS/panic
  kernel) and `src/prelude.lace` (safe Lace library), concatenated into the
  implicit `core` prelude by the module loader and directly included by the
  compiler source. `prelude.lace` provides checked strings, `Vec[T]` with its
  descriptor table/generation/growth/indexing/arena hooks implemented in
  Lace, `String_Builder`, typed output, diagnostics, and safe file helpers
  over the runtime kernel; the compiler only lowers `Vec[T]` syntax/lvalue
  operations to prelude procedures (no C vector runtime is emitted). The
  compiler's string, vector, builder, diagnostics, and lexer paths use these
  safe APIs; its AST/state graph nodes remain `raw_ptr` internals pending the
  deferred safe-borrow/owner-token work.

### Target safety model (Phase A baseline implemented; later phases planned)

This is the Ada-inspired direction chosen for Lace; it avoids both tracing GC
and a Rust-style borrow checker. Phase A runtime checks, zero-init, typed
formatting, panic handling, and the `unchecked` boundary are implemented;
ranges, distinct/modular types, non-null pointers, pools/finalization, and
contracts remain to be implemented (`[]T` slices are implemented).

- **Ranges and checked subtypes:** `Percent: type i32 range 0..100;` checked on
  assignment, arguments, returns, fields, and conversions.
- **Strong/distinct typing:** no implicit numeric widening/narrowing or mixing
  of distinct types (`Meters` vs `Seconds`); explicit checked conversions.
- **Modular types** for intentional wrapping arithmetic; ordinary arithmetic
  is checked for overflow, division/modulo by zero, and bad shift amounts.
- **Typed arrays and slices:** arrays carry bounds; `[]T` is a fat slice with
  checked indexing and half-open `start:end` slicing over arrays, `Vec[T]`,
  and slices; non-escaping `[]T` slices are statically loan-checked and lower
  to plain `(data, length)` views, while `Vec_View[T]` is the opt-in
  owner-validated Vec view. No pointer arithmetic in safe code.
- **Access types / nullability:** target is non-null `*T` with explicit
  nullable form (`?*T` or `Option[*T]`). Current Phase A.5 implements `*T` as
  a nullable opaque safe access value combining scope-checked borrows, heap
  handles, and arena handles with runtime null/generation/scope/arena checks;
  non-escaping `&` borrows are checked at compile time and lower to plain C
  pointers when proven. `new T` allocates zero/default-initialized storage (OOM
  panic); `release` invalidates heap handles; `arena` blocks bulk-release arena
  handles. Non-null/nullable split remains future work; opt-in runtime
  owner-checked escape references/views (`Checked_Ref[T]`, `Vec_View[T]`)
  are implemented.
- **Deterministic memory management:** first-class arenas and scoped pools are
  implemented; `defer` is explicit, while destructors/finalization and
  first-class pool values remain future work. Graphs/shared data use arenas
  with generation-checked handles, or opt-in reference-counted `Rc`/`Weak`;
  no GC.
- **Discriminated choices:** `match` is exhaustive and traps via the panic
  runtime on invalid tags (including the uninitialized `_tag = -1` sentinel);
  direct `_tag`/payload access is confined to `unchecked`.
- **Contracts:** `requires`/`ensures` at the top of procedures, checked in
  development builds and optionally statically provable later (SPARK-like
  subset).
- **`unchecked` boundary:** `raw_ptr[T]` raw operations (dereference, pointer
  arithmetic/indexing, pointer/integer/`void_ptr` casts), manual
  allocation/deallocation (`malloc`/`calloc`/`free`), direct choice union
  access, inline FFI/varargs, and unchecked conversions live only in
  `unchecked { ... }` blocks or `@unchecked proc` declarations (safe signature,
  trusted body). Safe code uses `*T`, `&x`, `new T`, `release`, and `arena`
  scopes; invalid null/stale/scope/arena access panics instead of C UB.
- **Checked runtime behavior:** bounds/range/overflow/division/shift/cast checks
  lower inline in generated C (macros/statement expressions with
  `__builtin_*_overflow`, operands evaluated once, constant folding); safe
  `*T` access lowers through inline statement-expression checks (cold panic
  calls only), and a conservative local proof omits checks for non-escaping
  locals initialized directly from `new T` or safe `&lvalue`. Failures call
  the shared cold runtime hook printing file/line to stderr and exiting 101.
  Checks stay on by default; build profiles/sanitizers deferred to Phase E.
- **Zero/default initialization:** locals, structs, and arrays are zero/default
  initialized deterministically; choice values use an invalid `_tag = -1`
  sentinel until assigned. No uninitialized-memory UB.
- **Typed formatting:** safe code uses typed `print`/`println`/`eprintln`
  (later `format`) instead of C format strings; `printf`/`sprintf` are removed
  from safe builtins and any C-varargs FFI is usable only through
  `@extern`/`@unchecked` wrappers in `core`.

### Safe pointer / memory model (Phase A.5, implemented)

- `*T` is an opaque safe access type. In general and at handle boundaries it is
  a two-word value (`{data, meta}` in generated C) holding a borrow, heap handle,
  or arena handle; statically proven borrows are lowered directly to `T*`
  variables/parameters in generated C.
- `&x` and non-escaping interior borrows (`&p.field`, `&local.field`, etc.) are
  checked by `borrow_analysis.lace`: borrow values cannot escape via return,
  outer-scope storage, escaping calls, or aggregate stores outside the loan's
  lifetime; releasing a borrow or releasing/mutating an owner while a loan is
  live is a compile error (flow-sensitive liveness allows release after last
  use or on non-continuing branches). Proven local borrows and non-escaping
  call-scoped parameters lower to plain C pointers with no scope-token or
  dereference validation (computed by greatest fixed-point elimination so
  non-escaping pass-through wrappers and borrow-local forwarding lower to
  plain `T*` as well); non-plain borrow fallback keeps scope-token checks.
- Proven `[]T` slices lower to plain `{data, length}` structs (`__lace_slice`)
  with inline range/index checks (`__lace_slice_make`, `__lace_slice_addr`)
  and static loan tracking against their backing array/Vec/slice owner.
- `Checked_Ref[T]` (`{owner, target}` in prelude) and `Vec_View[T]`
  (`{owner Vec, start, len}` in prelude) are opt-in runtime-checked views:
  they may escape lexical scopes and survive `release`/Vec reallocation.
  `Checked_Ref` stores the owner access handle and field address and checks
  handle generation (`__lace_owner_handle_alive` inline lowering of
  `checked_owner_alive`) before reading; borrow-backed or released owners
  fail closed (`is_valid` false, `try_get` false, `get` panics). `Vec_View`
  checks the live Vec descriptor generation and current length so
  reallocation cannot dangle it.
- `new T` returns a heap handle, zero/default initializes `T`, panics on OOM.
  Persistent heap slots use generations; `release(h)` frees payload, bumps
  generation, recycles slots, and invalidates copies; stale/double/borrow/arena
  release panic.
- `arena name { ... }` activates an ambient arena allocator for `new` in the
  block and called functions; normal exit/return/break/continue releases all
  arena objects and restores the previous arena; stale arena handles panic.
- `Vec[T]` descriptors are allocated from the active arena when created in an
  arena scope (arena exit invalidates/frees them), otherwise from the heap
  (explicit `vec_free`); scope pool blocks do not own vectors and fall back to
  the surrounding arena/heap. Handles carry IDs plus generations so descriptor
  IDs can be reused safely after free or arena exit.
- `raw_ptr[T]` is raw `T*` for `@extern` FFI and unchecked operations. The
  core FFI/runtime bridge and compiler AST/state graph nodes still use
  `raw_ptr[T]` and trusted `@unchecked` procs; compiler string/vector/builder/
  lexer code and user-safe code need no `unchecked` for `*T`, `new`, `release`,
  `&x`, `arena`, checked strings, or `Vec[T]`.
- Initial representation is two words and opaque; an 8-byte packed handle/table
  or split borrow type can be added later behind the same semantics/FFI ABI.

## Compiler architecture

```
src/         Lace-written self-hosted compiler (primary target)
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
  (e.g. `import math;` → `std/math.lace`). `std/process.lace` exposes safe
  process execution, arguments, environment access, and exit handling;
  `std/builder.lace` implements language-native executable build targets.
- **`src/` (self-hosted compiler):** `main.lace` includes `runtime.lace`,
  `prelude.lace`, `tokenize.lace`, `ast.lace`, `modules.lace`,
  `static_analysis.lace`, `init_analysis.lace`, `handle_analysis.lace`,
  `borrow_analysis.lace`, `codegen.lace`, and `error.lace`. `modules.lace` loads/rewrites/concatenates
  the import graph for user programs while `include` remains the internal
  compiler-module concatenation mechanism.
  `runtime.lace` is the small trusted kernel (libc `@extern` declarations,
  panic/assert runtime, C-string/file syscall and process bridge); `prelude.lace` is
  the safe Lace library layer (checked immutable strings and helpers, `Vec[T]`
  descriptor table/operations, `String_Builder`, typed `print`/`println`/
  `eprintln`, diagnostics, safe file I/O). The module loader concatenates both
  into the implicit `core` module; raw externs are not callable from safe
  code. The compiler source uses `Vec[T]`, safe strings/builders, and these
  core helpers throughout its lexer/parser/analysis/codegen paths; AST/state
  graph nodes remain `raw_ptr[T]`/trusted `@unchecked` internals for now.
  `memory.lace` is a work-in-progress allocator. `error.lace` renders source
  diagnostics, and `hash.lace` provides hashing helpers.
- **Generated C:** C99 compiled with `-fno-builtin`; procedure `main` becomes
  `_lace_main` and the compiler emits type definitions, prototypes, procedure
  bodies, the small runtime support/check helpers, and a C `main` wrapper into
  `out.c`. Vector descriptors and collection operations are compiled from
  `prelude.lace`; `codegen.lace` no longer emits a C vector descriptor runtime.
- **Bootstrap seed:** `bootstrap/lace.c` is the current compiler's generated C.
  After editing `src/*.lace`, run `./scripts/bootstrap.sh --update` to refresh
  it; `scripts/bootstrap.sh` verifies stage2/stage3 generated C are identical
  and match the seed.
- **Self-hosting rule:** language features needed by `src/*.lace` are the only
  features that block the bootstrap (notably complete `match`/choice handling,
  dynamic-array codegen, struct/pointer codegen, and generic/default-argument
  support used by the compiler source).

## Build, compile, and test

The compiler CLI is `lace [OPTIONS] FILE.lace` (`LACE_PATH` can also add
colon-separated module search directories). Default output names are `out.c`
and `out`; `-o NAME` uses `NAME` as base name (binary `NAME`, C file `NAME.c`),
`--c-out PATH` writes C to exact `PATH`, and `--emit-c` stops after writing C.
Direct `cc` invocations by `lace` use `-std=c99 -fno-builtin` with `-O2 -g` by
default (`--debug` selects `-O0 -g3`, `--release` selects `-O3 -g0`), honor `CC`
(including multi-word `CC` wrappers) and `CFLAGS`, and accept extra C/linker
flags via `--cc-flag FLAG` and `-l LIB` / `-L DIR` (also `-lLIB` / `-LDIR`).
`--forbid-unchecked` rejects `unchecked { ... }` blocks and `@unchecked proc`
declarations (including generic ones) in non-`core` modules while leaving the
trusted `core` prelude/runtime usable. Compiler user errors exit **1**, internal
compiler bugs (`compiler_bug`/`compiler_bug_assert`) print
`Internal compiler error` and exit **70**, and compiled-program runtime panics
exit **101**; compiler errors, warnings, and notes all go to **stderr** with
context lines and `^` caret underlines (ANSI color only on a TTY with `NO_COLOR`
unset), keeping compiler stdout clean. `lace build.lace` instead compiles
`.lace-builder`, executes it with the remaining arguments, and exits with its
status. `std/builder` targets support `set_forbid_unchecked(&t, true)`
(`Target.forbid_unchecked`). The root `build.lace` uses `std/builder` to produce
`.build/lace`; `lace build.lace --test` also runs the regression suite with
that compiler. The C-seed bootstrap remains independent of build scripts.

```sh
# Verify the self-hosting fixed point using only cc:
./scripts/bootstrap.sh

# Refresh bootstrap/lace.c after changing src/*.lace:
./scripts/bootstrap.sh --update

# Run program regression tests (builds the compiler from bootstrap/lace.c):
python3 tests/run.py

# Build the compiler through the language-native build script:
./lace build.lace                  # debug (-O0 -g3)
./lace build.lace --release        # release (-O3 -g0)
./lace build.lace --test

# Compile and run a sample manually:
cc -std=c99 -fno-builtin bootstrap/lace.c -o /tmp/lace-compiler
/tmp/lace-compiler samples/fib.lace    # writes out.c and compiles ./out
./out
```

Notes:

- The original Rust compiler is archived in `archive/rust/` (`src/`,
  `Cargo.toml`, `Cargo.lock`) and is NOT required for bootstrap or tests. Do not
  build or add features there; modify `src/*.lace`.
- Compiler debug output is gated by `DEBUG_MODE` in `src/main.lace` (currently
  `false`). Keep generated code free of debug noise.
- Test cases live in `tests/cases/<name>/` with `main.lace`, `expected.stdout`,
  optional `expected.stderr`, and optional `expected.exit`; a case with
  `expect_compile_error.txt` expects
  compilation to fail and the compiler output to contain that text. The runner
  copies `src/runtime.lace` and `src/prelude.lace` into each test's temp
  directory so cases load the implicit `core` prelude; test cases can have
  subdirectories for module files (`std/`, `lib/`). Optional `compiler_args.txt` passes CLI flags/arguments to
  the compiler and `binary_name.txt` names the expected output binary (for
  testing `-o`/`-I`). Optional `expect_source_contains.txt` and
  `expect_source_not_contains.txt` contain one substring per line checked
  against generated C (`<binary>.c`), used for check-elision assertions.
  Optional compiler-diagnostic checks: `expected_compiler_exit.txt` (exact
  compiler exit code), `expected_compiler_stderr.txt` and
  `expected_compiler_stdout.txt` (exact stream contents; empty file asserts
  empty), `expect_compiler_stderr_contains.txt` and
  `expect_compiler_stderr_not_contains.txt` (one substring per line). Optional
  `compiler_env.txt` (`KEY=VALUE` lines) sets environment variables for the
  compiler subprocess. `repo_source.txt` (path relative to repo root, e.g.
  `samples/tour.lace`) uses a repo file as `main.lace` without duplicating it;
  `expect_c_file.txt` (expected generated C path, for `--emit-c`/`--c-out`)
  checks compilation output without running a binary and
  `expect_files_absent.txt` lists files that must not exist after compilation.
  Use `python3 tests/run.py --compiler BIN` to test a specific compiler binary,
  `--filter SUBSTR` for subsets, and `--show-output` (or `-o`) to print expected
  vs actual program stdout/stderr for each executed case.
- `samples/` contains standalone example programs (they rely on implicit
  `core` and resolve modules from the repo root). `samples/tour.lace` is the
  canonical user-code syntax/idiom tour and is compiled and run by `tests/run.py`
  via `tests/cases/tour_sample/` — keep it updated when user syntax changes.

## Code style and conventions

- **Files:** one concept per file; compiler modules mirror the pipeline
  (`tokenize`, `ast`, `static_analysis`, `codegen`, `error`).
- **Naming:** types `PascalCase`; procedures, variables, and fields
  `snake_case`; constants `UPPER_CASE`.
- **Declarations:** prefer explicit `name: Type = value` in compiler code
  where types matter; `:=` for obvious inference.
- **Structs:** fields inside `type struct { ... }` may be comma- or
  newline-separated; prefer newline-separated fields in semicolon-free code.
- **Choice types:** declare each variant payload as a named struct type
  (e.g. `Type_Builtin`) and list those types in `type choice { ... }`.
- **Comments:** `//` for normal comments; preserve explanatory layout
  comments in generated C only where useful. TODO comments should name the
  missing behavior.
- **Errors:** user-facing lexer/parser/typechecker/borrow/unchecked-boundary
  diagnostics go through `error.lace` (`compile_error` / `compile_error_at` /
  `report_warning_at`, with dialect hints where common non-Lace syntax appears);
  they exit 1 and never print compiler source `file:line` locations. True
  internal compiler invariant failures use `compiler_bug` /
  `compiler_bug_assert` (exit 70). Do not use `panic`/`todo`/`unreachable` for
  user code errors.
- **Includes/imports:** compiler modules are textually included from
  `src/main.lace`; user programs use `import` and get `core` implicitly.

## Current limitations and known gaps

- The compiler self-hosts and reaches a byte-identical fixed point, but the
  language surface is still small (no visibility modifiers, generic choices
  unsupported, generic type arguments must be explicit; omitted struct fields
  are default-initialized; fixed-array struct fields are still a codegen
  limitation). Slice loan provenance is not propagated through struct-field
  reads (`s := bag.items`) or struct-wrapped returns (`return Bag{s}`); static
  slice escape checks apply to direct `[]T` variables, slice expressions, and
  direct `[]T` return types (use `Vec_View` for escaping Vec-backed views).
- Phase A/A.5 safety is implemented: checked integer arithmetic/division/
  shifts/casts, fixed/dynamic bounds checks, recursive zero/default
  initialization with choice `_tag = -1` traps, typed formatting, unified safe
  `*T` access values (scope-checked borrows, `new T` heap/arena/pool handles
  with generations, safe `release`), inline safe-pointer checks with
  conservative static elision, first-class `Arena` values (`arena_new`,
  `with arena`, `release(a)`), scoped `Pool[T]` blocks, flow-sensitive
  definite-initialization diagnostics for non-zeroable types, `raw_ptr[T]`
  raw/FFI pointers, `[]T` slices with static loan checks and zero-cost
  `(data, length)` lowering, opt-in runtime owner-checked `Checked_Ref[T]` and
  `Vec_View[T]` views, and the `unchecked` boundary. Still missing:
  ranges/distinct/modular types, index types, non-null/nullable pointer split,
  first-class `Pool` values, finalization, contracts, and representation
  compaction. The safe core is split into `src/runtime.lace` (small trusted
  kernel) and `src/prelude.lace` (safe prelude + Lace `Vec[T]` runtime); the
  compiler's string/vector/builder/lexer/diagnostic paths use it, with
  `@unchecked` removed from pure helpers. Implicit numeric conversions remain
  for Phase B; the runtime FFI bridge and compiler AST/state graph nodes still
  use `raw_ptr[T]` + trusted `@unchecked` procs; non-escaping static borrows
  (including non-escaping pass-through chains) are lowered to plain pointers,
  and `Checked_Ref`/`Vec_View` handle runtime-determined/escaping interior
  views at opt-in runtime cost.
- `string` safe indexing/length prints and frees validate the string
  descriptor; legacy id-0 string structs from literals or old core helpers are
  treated as immortal trusted bytes. Safe code cannot read `.ptr` or construct
  `string{...}` without `unchecked`.
- `Vec[T]` (and `[+]T` sugar) uses generation-checked descriptor handles;
  append/insert accept rvalue expressions, explicitly freed or arena-owned
  descriptors invalidate all copies, and vectors cannot be individually freed
  from a scope pool (pool contexts fall back to arena/heap). First-class
  vector literals remain future work (`[]T` slices over vectors exist).
- String literals decode C-style escapes (`\n`, `\t`, `\r`, `\0`, `\\`, `\'`,
  `\"`) in the tokenizer; `.length` and byte indexing use decoded bytes.
  Generated literal byte arrays also include a trailing NUL byte for C APIs.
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
