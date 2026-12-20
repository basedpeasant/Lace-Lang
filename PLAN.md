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
- [ ] Checked arithmetic rules: overflow, division/modulo by zero, shifts;
      panic behavior and how checks interact with `u64`/`i64`.
- [ ] Index types for arrays/slices and whether array bounds are in the type.
- [ ] Slice representation and safety rules; relation to existing `[+]T`
      dynamic arrays and `*T`.
- [ ] Nullable vs non-null access types (`*T`, `?*T`, `Option[*T]`), and
      interaction with `void_ptr`, `0`/null literals, and FFI.
- [ ] Choice tag safety: no union access without matching, construction checks,
      exhaustive `match`, behavior on corrupted/missing tags.
- [ ] Definite-initialization and default-zero rules for locals, structs, and
      arrays (revisit the existing array-zeroing note).
- [ ] Whether immutable bindings are the default (`let`/plain binding) and how
      mutability is written; impact on existing `lace/` code.
- [ ] Format-string checking for `printf` vs replacing it with typed printing.

### Memory model (no GC, no Rust borrow checking)
- [ ] Storage-pool/access-type rules: pool ownership, scope/accessibility
      rules for non-escaping safe references, and compile-time diagnostics.
- [ ] Pools vs arenas naming/API (`pool_new`, `Pool(T)`, etc.) and how `defer`
      and destructors interact with cleanup.
- [ ] Generational handle semantics (`Handle(T)`) for shared/cyclic data,
      including overhead and failure mode on stale handles.
- [ ] Opt-in `Rc`/`Weak` support or rejection; decide whether cycles are
      statically rejected or documented as a limitation.
- [ ] What must remain accessible through `unsafe`: raw pointers, pointer
      arithmetic, unchecked indexing, casts, `free`, inline FFI.
- [ ] How much of `core.lace` (libc bindings, string/array helpers) moves behind
      safe wrappers/`@extern` shims.
- [ ] Deterministic finalization order and interaction with existing `defer`.

### Contracts and verification
- [ ] Contract syntax (`requires`/`ensures`), default argument handling, and
      runtime-check policy in debug vs release builds.
- [ ] How contracts interact with panics/exit codes and `#FILE`/`#LINE`.
- [ ] Whether a SPARK-like static-analysis subset is pursued, and which
      language subset it restricts.

### Runtime and C lowering
- [ ] Uniform panic/trap runtime in generated C; no C UB from safe constructs.
- [ ] How bounds/range/overflow checks lower to C and are configured per build
      profile.
- [ ] Debug sanitizer flags (ASan/UBSan/stack protector) and allocator
      poisoning/leak/double-free detection plan.
- [ ] Safety-profile switches (`safe`/`unsafe` lint modes) and migration
      warnings.

## Priority 3 — Implement safety in the self-hosted compiler

Order chosen to keep the bootstrap working at each step.

### Phase A — Hardening and unsafe boundary
- [ ] Add `unsafe` blocks/procedures and classify `@extern` calls/pointer ops
      as unsafe.
- [ ] Bounds checks for fixed arrays and dynamic arrays/slices.
- [ ] Checked arithmetic and explicit checked casts.
- [ ] Definite initialization analysis.
- [ ] Panic runtime and debug build sanitizer flags.
- [ ] Typed/checked formatting replacing untyped `printf` in safe code.

### Phase B — Type-level data safety
- [ ] Constrained range subtypes, distinct types, modular types.
- [ ] Non-null `*T` + explicit nullable form; typed failure via
      `Option`/`Result`/choice types.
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
- [ ] Conformance tests for every runtime check and unsafe-boundary rejection.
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
