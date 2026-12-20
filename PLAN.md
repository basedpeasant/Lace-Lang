# Lace Plan

Status: living document. Check items off as they are completed. Decisions that
need validation as the language/compiler grow are marked as checkboxes.

## Priority 1 — Close the bootstrap (self-hosting first)

Goal: the Lace-written compiler in `lace/` compiles itself to a working binary
without the Rust compiler in the loop. No new safety features are started
before this unless they are strictly required by the compiler source.

### Missing compiler capabilities
- [x] Audit `lace/*.lace` for every syntax/feature it uses and list unsupported
      constructs in `lace/static_analysis.lace` and `lace/codegen.lace`.
- [x] Finish `match` codegen and exhaustive-match handling.
- [x] Finish choice type construction/tag handling (including initialization
      currently relying on field order).
- [x] Finish dynamic-array `[+]T` codegen needed by the compiler.
- [x] Finish struct/pointer/array codegen paths used by `lace/`.
- [x] Finish generic procedures/monomorphization and default arguments needed
      by `core.lace` and compiler modules.
- [x] Fix any remaining include/error-reporting gaps needed to compile
      `lace/main.lace`.

### Bootstrap validation
- [x] Rust compiler compiles `lace/main.lace` to a stage-0 compiler binary.
- [x] Stage-0 compiler compiles `lace/main.lace` to a stage-1 binary.
- [x] Stage-1 compiler compiles `lace/main.lace` to a stage-2 binary.
- [x] Stage-1 and stage-2 behave identically and generated C converges
      (byte-identical: stage0/stage1/stage2 C all matched; `scripts/bootstrap.sh`
      now verifies stage2.c == stage3.c from the committed seed).
- [x] Add a scripted bootstrap/regression harness and run it in CI
      (`scripts/bootstrap.sh`, `tests/run.py`, `.github/workflows/ci.yml`).
- [x] Decide when to freeze/deprecate the Rust compiler (after fixed point):
      frozen now; `bootstrap/lace.c` is the canonical seed and bootstrap/tests
      no longer use Rust. The original Rust compiler is archived under
      `archive/rust/` for historical reference only.
- [x] Remove or clearly mark `cel2/` as experimental (not present in the tree).

## Priority 1.5 — Language surface / ergonomics (before safety)

Goal: make everyday programs pleasant enough and freeze the syntax/type surface
before adding safety checks. Keep the bootstrap fixed point green throughout.

Status: all items below are done. The language surface is ready to freeze;
visibility modifiers and generic choices are deliberately deferred.

- [x] Variadic parameters (`args: ...`) lowered to a generated choice type from
      call-site types + match-arm types, exhaustive match, by-value bindings,
      and compiler-synthesized array/count parameters.
- [x] Implement Pascal-style `print`/`println` in Lace on top of variadic
      arguments (comma-separated values formatted by type, no format string);
      buffer output in `String_Builder` and migrate compiler diagnostics/panics
      off `printf` to typed printing.
- [x] Proper `import` / module system: `import foo;`, relative path imports,
      selective `import foo: bar, baz;`, aliases (`as`), implicit core prelude,
      load-once canonical paths, acyclic graph errors, per-module C name
      mangling, `-I`/`LACE_PATH` module search paths, `std/` layout. (Visibility
      modifiers and generic choices deferred for now.)
- [x] Generic structs (instantiation syntax, monomorphization, nested/pointer
      uses, tests) and generic procedures using/accepting generic structs.
      (Explicit type arguments required; generic choices not supported yet.)
- [x] `defer` in the self-hosted parser/codegen (block-scoped LIFO cleanup on
      block exit, return, break, continue; evaluated at cleanup time).
- [x] Paper cuts: escaped-string literal length/indexing, `array_append` with
      rvalue expressions, negative literals.

## Priority 2 — Safety design decisions to validate before implementation

These are the design choices for the Ada-like safety model. Each must be
checked against real compiler code and the self-hosted parser/typechecker
before committing to syntax or semantics.

### Type system and checks
- [ ] Range-subtype syntax and semantics (`type i32 range lo..hi`), including
      whether bounds are inclusive, and how constants/negative values work.
- [ ] Distinct-type syntax and conversion rules; which conversions are implicit
      (ideally none between numeric/distinct types).
- [ ] Modular/wrapping type semantics and operators.
- [x] Checked arithmetic rules: ordinary integer `+ - *`, unary minus, `/`,
      `%`, and shifts are checked in the result type; overflow, division/modulo
      by zero, signed `min / -1`, and out-of-range shift counts call the panic
      runtime (exit 101). Ordinary unsigned arithmetic is checked too; modular
      types (`mod 2**N`) will provide explicit wrapping later. Checked `cast`
      panics on unrepresentable values; unchecked conversions require
      `unchecked`. Constants are folded/checked at compile time. Lower checks to
      inline C macros/statement expressions using `__builtin_*_overflow` (or
      safe range comparisons), evaluating operands once, with only the failure
      path calling the out-of-line cold panic helper — no function call per
      operation. If a future profile suppresses overflow checks, lowering must
      use defined wrapping (not C signed-overflow UB).
- [ ] Index types for arrays/slices and whether array bounds are in the type.
- [ ] Slice representation and safety rules; relation to existing `[+]T`
      dynamic arrays and `*T`.
- [ ] Nullable vs non-null access types (`*T`, `?*T`, `Option[*T]`), and
      interaction with `void_ptr`, `0`/null literals, and FFI.
- [x] Choice tag safety: direct choice union `_tag`/payload access requires
      `unchecked`; `match` is exhaustive and traps via `__lace_panic` on an
      invalid tag (including the `_tag = -1` uninitialized sentinel);
      construction checks pick valid variant tags.
- [x] Definite-initialization and default-zero rules: all locals, structs,
      and arrays are deterministically zero/default-initialized (`0`, `false`,
      null pointers/`void_ptr`, zero `string`, recursively zeroed aggregates).
      Choice values use an invalid `_tag = -1` sentinel and trap/panic on
      invalid tag access/match until initialized. Definite-initialization
      analysis remains useful later for non-zeroable types (non-null `*T`,
      resources) and diagnostics, but zero-init is the baseline rule.
- [ ] Whether immutable bindings are the default (`let`/plain binding) and how
      mutability is written; impact on existing `lace/` code.
- [x] Typed formatting instead of C format strings: safe code uses typed
      `print`/`println` (and later `format`/`eprintln`) built on the generated
      variadic choice/exhaustive match. `printf`/`sprintf` are removed from the
      safe builtin set and emitted program prelude; C-varargs calls become
      `@extern` FFI usable only from `unchecked`/`@unchecked` wrappers in `core`.
      Compiler diagnostics/tests/samples already use typed printing.

### Memory model (no GC, no Rust borrow checking)
- [ ] Storage-pool/access-type rules: pool ownership, scope/accessibility
      rules for non-escaping safe references, and compile-time diagnostics.
- [ ] Explicit `Arena` values and typed `Pool[T]` API (`pool_new`, `Pool(T)`,
      etc.). Lexical `arena name { ... }` blocks with ambient allocation are
      implemented; named blocks are currently scope labels and do not yet bind
      a first-class value. `defer` remains explicit (no RAII).
- [x] Generational handle semantics for safe `*T`: heap/arena handles carry a
      slot + generation, `release` bumps generation and safely recycles slots,
      stale/double release panic; borrows carry runtime scope tokens.
      `Pool[T]`/shared/cyclic graph handles remain future work.
- [ ] Opt-in `Rc`/`Weak` support or rejection; decide whether cycles are
      statically rejected or documented as a limitation.
- [x] What must remain accessible through `unchecked`: `raw_ptr[T]` raw
      operations (dereference, arithmetic, indexing, integer/pointer/`void_ptr`
      casts), manual allocation/deallocation (`malloc`/`calloc`/`free`/
      `realloc`), `@extern`/C-varargs FFI, unchecked array indexing/slicing,
      direct choice union access, and unchecked casts, via `unchecked { ... }`
      blocks or `@unchecked proc` declarations (safe signature, trusted body).
      `*T` is an opaque safe access value: `&x` is a scope-checked borrow,
      `new T` is a zero/default-initialized heap or arena handle (OOM panics),
      deref/field/pointer-subject `match` are checked, and `release` safely
      invalidates handles with generation checks. Default representation is
      two words; pointer-size compaction is deferred behind the opaque layer.
- [x] `core.lace` FFI split for Phase A: libc functions remain `@extern`
      declarations whose calls require `unchecked`; `core` helper procedures
      (`print`/`println`/`eprintln`, string/dynamic-array/diagnostic helpers)
      are `@unchecked` trusted bodies with safe signatures. Safe callers cannot
      invoke the raw `@extern` procedures directly; later pool/finalization work
      can replace the manual allocation helpers.
- [ ] Deterministic finalization order and interaction with existing `defer`.

### Contracts and verification
- [ ] Contract syntax (`requires`/`ensures`), default argument handling, and
      runtime-check policy in debug vs release builds.
- [ ] How contracts interact with panics/exit codes and `#FILE`/`#LINE`.
- [ ] Whether a SPARK-like static-analysis subset is pursued, and which
      language subset it restricts.

### Runtime and C lowering
- [x] Uniform panic/trap runtime decision: generated C uses one shared
      out-of-line runtime hook (`__lace_panic(kind, file, line)`) that prints a
      diagnostic to stderr with `#FILE`/`#LINE`, then exits with fixed code 101
      (no exceptions/handlers initially; freestanding/trap lowering can reuse
      the hook later). User `panic`/`assert` share the diagnostic format.
- [x] Check lowering decision: bounds/range/overflow/shift/division/cast checks
      lower to inline C expressions/macros (no call on the happy path; cold
      panic branch only), with compile-time elimination for constants and
      trivial cases. Typed `*T` access currently lowers through centralized
      runtime helpers over the opaque two-word access value (slot/generation/
      scope checks); check inlining and representation compaction are deferred
      behind the opaque layer. Checks are enabled by default; build-profile
      configuration is deferred to Phase E.
- [ ] Safety-profile switches (`safe`/`unchecked` lint modes) and migration
      warnings.
- [ ] Debug sanitizer flags (ASan/UBSan/stack protector), profiles, and
      allocator poisoning/leak/double-free detection plan — moved to Phase E
      build tooling (see below).

## Priority 3 — Implement safety in the self-hosted compiler

Order chosen to keep the bootstrap working at each step.

### Phase A — Hardening and unchecked boundary
- [x] Add `unchecked { ... }` blocks and `@unchecked proc` declarations;
      classify pointer arithmetic/indexing, pointer/integer casts, unchecked
      indexing, direct choice union access, manual alloc/free, and
      `@extern`/C-varargs calls as requiring `unchecked`; wrap `core.lace` FFI
      helpers in `@unchecked` procs so safe code cannot reach them directly.
      `*T` is a unified safe access value: `&x` creates a scope-checked borrow,
      `new T` safely allocates zero/default initialized storage (OOM panics),
      deref/field/pointer-subject `match` are checked, `release(h)` safely
      invalidates heap handles, and `arena name { ... }` blocks provide ambient
      bulk allocation/release inherited by called functions. `raw_ptr[T]` is
      the raw pointer type for unchecked/FFI operations.
- [x] Bounds checks for fixed arrays and dynamic arrays (inline comparison +
      cold panic branch; fixed-array constant indices checked/folded at compile
      time; dynamic indexing binds the base once and is null-safe). Slices are
      still a Phase B feature.
- [x] Checked arithmetic and explicit checked casts, lowered inline via
      `__builtin_*_overflow`/range checks with operand temporaries and
      compile-time constant folding; division/modulo/shift checks included.
      Non-integer/pointer casts require `unchecked`.
- [x] Zero/default-initialize all locals, structs, struct literals (including
      omitted fields), and arrays recursively; set choice tags to an invalid
      `_tag = -1` sentinel and trap invalid tags in `match`. Dynamic-array
      fields default to an empty/null representation and `array_size`,
      indexing bounds, `array_free`, `array_append`, and `array_insert` handle
      it safely.
- [ ] Definite-initialization analysis for non-zeroable values/diagnostics
      (deferred until Phase B/C introduce non-null pointers/resources; current
      types are all zero-initializable and choices trap on use before
      assignment).
- [x] Uniform panic runtime: shared cold `__lace_panic` helper, stderr
      diagnostics with file/line, exit code 101; generated checks call it only
      on failure; `panic`/`assert`/`todo`/`unreachable` share the stderr
      format. (Sanitizer/profile flags moved to Phase E.)
- [x] Typed/checked formatting: remove `printf`/`sprintf` from safe builtins and
      generated prelude; expose typed formatting helpers (`print`/`println`,
      `eprintln`); C varargs wrappers live in `core` as `@unchecked` FFI only.

### Phase A.5 — Safe access values, release, borrow scopes, arenas (done)
- [x] Unified safe `*T` opaque access value (initial two-word `{data, meta}`
      representation) with tags for borrow, heap handle, arena handle, raw
      internal values, and nil; zero initialization is nil.
- [x] Persistent heap slot table with generations: `new T` returns a heap
      handle, zero/default initializes, panics on OOM; `release(h)` safely
      invalidates all copies, bumps generation, frees payload, recycles slots;
      stale use/double release/borrow release/arena release panic.
- [x] `&x` safe borrows with runtime scope tokens and scope cleanup on normal
      exit, `return`, `break`, and `continue`; escaped borrows panic as stale.
      Safe borrowing through pointers/dynamic storage is restricted for now.
- [x] `raw_ptr[T]` raw pointer type for FFI/unchecked arithmetic, indexing,
      casts; compiler/core internal pointer types migrated to `raw_ptr[T]`.
- [x] `arena name { ... }` lexical arena blocks with ambient allocator:
      `new` in the block and called functions allocates arena handles; normal
      exit/return/break/continue releases all arena objects; stale arena handles
      panic (`arena released`). Global heap handles remain valid.
- [x] Safe pointer equality/nil/`return 0`/struct initializer handling;
      typed formatting and previous Phase A checks preserved; linked-list
      sample uses safe `new`/`release` and no `unchecked`.
- [ ] Deferred: first-class explicit `Arena` values passed/returned across
      functions, typed `Pool[T]` API, safe borrows into heap/dynamic storage
      with owner tokens, static check elision, and opaque representation
      compaction (8-byte packed handle/table or split borrow reference).

### Phase B — Type-level data safety
- [ ] Constrained range subtypes, distinct types, modular types.
- [ ] Non-null `*T` + explicit nullable form; typed failure via
      `Option`/`Result`/choice types. (Phase A.5: `*T` is nullable opaque safe
      access value with runtime borrow/handle/arena checks; `new T` returns
      zero/default initialized `*T`; `raw_ptr[T]` is the raw pointer type.)
- [ ] Fat slices `[]T` with checked indexing/slicing and index types.
- [ ] Immutable-by-default bindings.
- [ ] Enforced exhaustive `match` and safe choice access.

### Phase C — Deterministic memory and pools
- [ ] Pool/allocator interface; grow `lace/memory.lace` into a debug allocator.
- [ ] Destructors/finalization and scope-based cleanup replacing manual free
      in safe code.
- [ ] Accessibility/scope rules for non-null access types.
- [ ] Arenas + generational handles for graphs/ASTs; port compiler data
      structures to validate the design.
- [ ] Decide and implement `Rc`/`Weak` (if retained).

### Phase D — Contracts and confidence
- [ ] `requires`/`ensures` runtime checking; optional proof subset.
- [x] Conformance tests for every Phase A runtime check (arithmetic, division,
      shifts, bounds, casts, choice tags, panic/assert) and
      unchecked-boundary rejection; later phases extend coverage to their
      checks.
- [ ] Fuzz/sanitizer runs of the self-hosted compiler.
- [ ] Re-bootstrap after every safety phase and confirm fixed point still holds.

### Phase E — Project/build tooling (deferred until after safety profile work)

Language-native build tooling in the spirit of `build.zig`/`first.jai`, written
in Lace. Do not start this until Phase A has settled compiler flags, build
profiles (debug/release check and sanitizer policy), and the process/filesystem
helpers needed by a build driver. Keep the minimal first version intentionally
small; no package manager or dependency fetching initially.

Prerequisites:
- [ ] Compiler CLI flags beyond `-I`/`-o`: C compiler/cc flags, profile
      (`Debug`/`ReleaseSafe`/`ReleaseFast` or equivalent), emit-C-only, etc.,
      aligned with Phase A safety-check lowering.
- [ ] Debug sanitizer flags (ASan/UBSan/stack protector), allocator
      poisoning/leak/double-free detection plan, and profile switch policy
      (moved here from Priority 2; checks remain on by default and any explicit
      suppression must keep defined behavior).
- [ ] `std/os`-style helpers: run process with argument array and clean exit
      code, environment/cwd control, directory creation/copy, and locating the
      compiler executable for recursive builds.

Minimal build system:
- [ ] `lace build` subcommand that compiles and runs `build.lace` using the
      compiler itself (plus a convenience wrapper for the repository compiler).
- [ ] `std/build` module with a simple target API: target name, main source
      file, module include directories (`-I`), output path (`-o`), and raw
      compiler/C flags.
- [ ] `build.lace` for the Lace compiler itself (eventually; bootstrap seed
      script remains for clean-checkout bootstrap).

Later build features (only when needed):
- [ ] Multiple targets and test targets (`build test`), run convenience
      (`lace run`), incremental/timestamp-based rebuilds.
- [ ] Link libraries, cross-compilation/cc selection, install rules.
- [ ] Decide whether packages/dependency locking belong in scope at all; if so,
      design them separately from the core build driver.

Details to decide when implementing:
- [ ] Build file name/location (`build.lace` vs `first.lace`), working
      directory and module search roots for build scripts.
- [ ] Whether build scripts invoke the compiler as a subprocess initially or
      call compiler internals in-process.
- [ ] How `build.lace` discovers/uses the installed compiler vs repository
      bootstrap seed.

## Priority 4 — Cleanup and documentation
- [x] Update `README.md` once self-hosting and safety semantics are decided.
- [x] Keep `AGENTS.md` as the design overview; move only actionable/open
      decisions into this file.
- [x] Redirect old notes in `remaining_items.md` into this plan or close them
      (file is not present; obsolete).
