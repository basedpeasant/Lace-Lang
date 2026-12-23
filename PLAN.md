# Lace Plan

Status: living document. Check items off as they are completed. Decisions that
need validation as the language/compiler grow are marked as checkboxes.

## Priority 1 — Close the bootstrap (self-hosting first)

Goal: the Lace-written compiler in `src/` compiles itself to a working binary
without the Rust compiler in the loop. No new safety features are started
before this unless they are strictly required by the compiler source.

### Missing compiler capabilities
- [x] Audit `src/*.lace` for every syntax/feature it uses and list unsupported
      constructs in `src/static_analysis.lace` and `src/codegen.lace`.
- [x] Finish `match` codegen and exhaustive-match handling.
- [x] Finish choice type construction/tag handling (including initialization
      currently relying on field order).
- [x] Finish dynamic-array `[+]T` codegen needed by the compiler.
- [x] Finish struct/pointer/array codegen paths used by `src/`.
- [x] Finish generic procedures/monomorphization and default arguments needed
      by `runtime.lace`/`prelude.lace` and compiler modules.
- [x] Fix any remaining include/error-reporting gaps needed to compile
      `src/main.lace`.

### Bootstrap validation
- [x] Rust compiler compiles `src/main.lace` to a stage-0 compiler binary.
- [x] Stage-0 compiler compiles `src/main.lace` to a stage-1 binary.
- [x] Stage-1 compiler compiles `src/main.lace` to a stage-2 binary.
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
- [x] Slice representation and safety rules; relation to owning `Vec[T]`
      growable arrays (`[+]T` alias) and `*T`: `[]T` is a non-escaping
      `(data, length)` fat slice over fixed arrays, `Vec[T]`, and other slices
      with half-open `x[start:end]`/`x[:]`/`x[start:]`/`x[:end]` syntax and
      `slice(...)`, checked indexing, and compile-time loan tracking against
      the backing owner (no owner-token runtime on `[]T`). Owner-token escape
      views are separate opt-in types: `Checked_Ref[T]` for handle interior
      fields and positional `Vec_View[T]` for `Vec[T]` (positional slices that
      must not alias raw storage without generation checks use `Vec_View`
      instead of `[]T`).
- [ ] Nullable vs non-null access types (`*T`, `?*T`, `Option[*T]`), and
      interaction with `void_ptr`, `0`/null literals, and FFI.
- [x] Choice tag safety: direct choice union `_tag`/payload access requires
      `unchecked`; `match` is exhaustive and traps via `__lace_panic` on an
      invalid tag (including the `_tag = -1` uninitialized sentinel);
      construction checks pick valid variant tags.
- [x] Definite-initialization and default-zero rules: all zeroable locals,
      structs, and arrays are deterministically zero/default-initialized (`0`,
      `false`, null pointers/`void_ptr`, zero `string`, recursively zeroed
      aggregates). Choice values use an invalid `_tag = -1` sentinel and
      trap/panic on invalid tag access/match until initialized. Flow-sensitive
      definite-initialization diagnostics now cover non-zeroable types
      (`Arena` and aggregates containing one): branches/returns/matches merge
      reachability, loops stay conservative, struct/array fields must be fully
      initialized, and zero assignment/`new` of non-zeroable aggregates is
      rejected. Phase B non-null pointers can reuse this analysis.
- [ ] Whether immutable bindings are the default (`let`/plain binding) and how
      mutability is written; impact on existing `src/` code.
- [x] Typed formatting instead of C format strings: safe code uses typed
      `print`/`println` (and later `format`/`eprintln`) built on the generated
      variadic choice/exhaustive match. `printf`/`sprintf` are removed from the
      safe builtin set and emitted program prelude; C-varargs calls become
      `@extern` FFI usable only from `unchecked`/`@unchecked` wrappers in `core`.
      Compiler diagnostics/tests/samples already use typed printing.

### Memory model (no GC, no Rust borrow checking)
- [ ] Storage-pool/access-type rules: non-escaping safe references into
      owned storage and compile-time accessibility diagnostics remain deferred.
- [x] First-class explicit `Arena` values (`Arena`, `arena_new`, `with arena
      a { ... }`, `release(a)`, named `arena name { ... }` binding) plus scoped
      typed pools written `nodes: Pool[T] { ... }`: `new T` uses the innermost
      matching pool (otherwise arena, otherwise heap), individual `release(h)`
      recycles a pool slot with generation invalidation, and scope exit
      releases the pool and invalidates escaped handles. First-class `Pool`
      values and `defer` remain explicit (no RAII).
- [x] Generational handle semantics for safe `*T`: heap/arena/pool handles
      carry a slot + generation, `release` bumps generation and safely recycles
      slots, stale/double release panic; non-escaping borrows are compile-time
      checked and plain-pointer lowered when proven, with runtime scope tokens
      on handle fallback borrows.
      Shared/cyclic graph handles remain future work.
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
- [x] Kernel/prelude split (`runtime.lace` + `prelude.lace`): the implicit
      `core` prelude is assembled from a small trusted `@unchecked` libc/OS/
      panic kernel (`runtime.lace`: C-string/file/process/syscall wrappers) and
      the safe Lace library (`prelude.lace`: `print`/`println`/`eprintln`,
      checked immutable strings, `Vec[T]`, `String_Builder`, diagnostics, safe
      file I/O). Safe callers cannot invoke raw `@extern` procedures directly.
- [x] Implement `Vec[T]` in `prelude.lace`: descriptor table, generation/reuse,
      growth, append/insert/resize/free, indexing, stale/double-free checks, and
      arena ownership hooks are Lace procedures; the generated C vector
      descriptor runtime/macros were removed and `codegen.lace` only lowers
      `Vec[T]` syntax/lvalue operations to prelude procedures. Runtime hooks
      connect arena enter/leave/release and string/vector conversions to the
      prelude implementation.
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
      trivial cases. Safe `*T` access now lowers through inline C
      statement-expression checks over the opaque two-word value (cold panic
      calls only on failure), and statically proven local handles/borrows omit
      checks entirely; representation compaction remains deferred behind the
      opaque layer. Checks are enabled by default; build-profile configuration
      is deferred to Phase E.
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
      `@extern`/C-varargs calls as requiring `unchecked`; wrap the core prelude/runtime FFI
      helpers in `@unchecked` procs so safe code cannot reach them directly.
      `*T` is a unified safe access value: `&x` creates a scope-checked borrow,
      `new T` safely allocates zero/default initialized storage (OOM panics),
      deref/field/pointer-subject `match` are checked, `release(h)` safely
      invalidates heap handles, and `arena name { ... }` blocks provide ambient
      bulk allocation/release inherited by called functions. `raw_ptr[T]` is
      the raw pointer type for unchecked/FFI operations.
- [x] Bounds checks for fixed arrays and dynamic arrays (inline comparison +
      cold panic branch; fixed-array constant indices checked/folded at compile
      time; dynamic indexing binds the base once and is null-safe). `[]T` slice
      range creation (`__lace_slice_make`) and indexing (`__lace_slice_addr`)
      also perform inline bounds checks with the shared exit-101 panic hook.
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
- [x] Definite-initialization analysis for non-zeroable values/diagnostics
      (implemented for `Arena` and aggregates containing it; reusable for
      Phase B non-null pointers).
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
- [x] `&x` safe borrows with runtime scope tokens on the handle-fallback path;
      non-escaping borrows now use compile-time checks (see static borrow phase
      below), including non-escaping interior borrows through handles/dynamic
      storage subject to lifetime/owner-freeze rules.
- [x] `raw_ptr[T]` raw pointer type for FFI/unchecked arithmetic, indexing,
      casts; compiler/core internal pointer types migrated to `raw_ptr[T]`.
- [x] `arena name { ... }` lexical arena blocks with ambient allocator:
      `new` in the block and called functions allocates arena handles; normal
      exit/return/break/continue releases all arena objects; stale arena handles
      panic (`arena released`). Global heap handles remain valid.
- [x] Safe pointer equality/nil/`return 0`/struct initializer handling;
      typed formatting and previous Phase A checks preserved; linked-list
      sample uses safe `new`/`release` and no `unchecked`.
- [x] First-class explicit `Arena` values passed/returned across functions:
      `a: Arena = arena_new()`, `with arena a { ... }` ambient activation that
      restores on all exits, named `arena scratch { ... }` binding usable
      inside its scope, `release(a)` with active/double/stale checks, and
      escaped arena handles becoming stale.
- [x] Scoped typed `Pool[T]` blocks without a leading `pool` keyword:
      `nodes: Pool[Node] { ... }`; `new T` chooses the innermost active matching
      pool (falling back to arena/heap), `release(h)` recycles one slot with a
      bumped generation, and scope/return/break/continue releases the pool and
      invalidates escaped pool handles. No `pool_add` API or first-class pool
      values yet.
- [x] Definite-initialization diagnostics for non-zeroable values (`Arena` and
      aggregates containing one), including reads, branch merges, early-return
      reachability, loop conservatism, match arms, struct/array literals,
      zero assignment, and defer checks.
- [x] Inline safe-pointer checks and conservative static elision (fresh
      non-escaping `new`/borrow locals).
- [x] Owning growable vectors `Vec[T]` (`[+]T` remains sugar) backed by a
      generation-checked runtime descriptor handle instead of a raw
      pointer+header: copies alias shared descriptors, append/insert/realloc
      updates the shared descriptor, `vec_free`/`array_free` invalidates every
      copy and reused IDs bump generations, stale access/double free panic
      instead of UAF. Descriptor creation records the active arena; arena exit
      invalidates/frees owned vectors, while scope pools fall back to
      arena/heap. Both `vec_*` and legacy `array_*` builtins are accepted;
      `vec_new(Type)` parses a real type and supports type inference.
- [x] Safe immutable `string`: dynamic strings are generation-checked
      descriptor handles owned by heap/arena, copies share immutable bytes,
      `string_from_bytes(Vec[u8])`/`string_to_bytes` copy across, and
      `string_free` invalidates every copy (literals/legacy static strings are
      immortal). Safe `.length`, `s[i]` bounds-checked byte access, printing,
      and copying/slicing/concatenation/equality helpers (`string_copy`,
      `string_slice`, `string_concat`, `string_equal`, `string_starts_with`)
      validate handles and arena liveness; `.ptr` access and direct
      `string{...}` construction require `unchecked` and are confined to the
      trusted FFI bridge.
- [x] Adopt the safe core in the compiler: `src/runtime.lace` (kernel) +
      `src/prelude.lace` (safe library and Lace `Vec[T]` runtime) form the
      implicit prelude; compiler string, vector, builder, diagnostics, lexer,
      and file-loading paths use the safe APIs, and `@unchecked` annotations
      were removed from pure compiler helpers. Compiler AST/state graph nodes
      still use `raw_ptr[T]` and trusted `@unchecked` bodies pending safe
      borrows into owned storage.
- [x] Static non-escaping borrow analysis (`borrow_analysis.lace`): borrow
      provenance and loan/owner tracking across aliases, backward liveness of
      loans, scope/return/call/aggregate escape checks, release-of-borrow
      rejection, owner invalidation checks for `release`/`vec_free`/Vec
      mutations and user-procedure parameter effect summaries. Interior borrows
      through pointers/dynamic storage are allowed within the non-escaping rules
      instead of requiring `unchecked`. Raw pointers and `unchecked` stay outside
      these checks.
- [x] Zero-cost lowering of proven borrows: non-escaping local borrow variables
      and non-escaping call-scoped `*T` parameters (when all call sites pass local
      borrows) lower to plain `T*` C variables/parameters; their dereferences,
      field accesses, and nil comparisons lower directly without handle/scope
      runtime checks, and scopes without non-plain borrows omit runtime
      `__lace_scope_enter`/`__lace_scope_exit` calls. Non-plain borrow fallback
      retains the checked access-value representation. Tests/source checks
      verify absence of scope/borrow runtime calls on proven paths.
      Plain-pointer eligibility is computed by greatest fixed-point
      elimination, so non-escaping pass-through wrappers forwarding a borrow
      parameter to other plain callees and borrow locals initialized from
      `&local` and only passed to plain callees also lower to plain `T*`.
- [x] Slices `[]T` and opt-in runtime owner-checked views (Phases 5):
      `[]T` over fixed arrays, `Vec[T]`, and slices (`is_slice` on `Type_Array`,
      `__lace_slice` `{data, length}` C representation, `slice(...)` and
      colon-range bracket parsing, inline range/index checks, static
      non-escaping loan/liveness/scope checks in `borrow_analysis.lace`).
      `Checked_Ref[T]` (generic struct in `prelude.lace` holding owner `*u8`
      access handle + target address; intrinsic constructor
      `checked_ref(owner, owner.field)` restricted to direct fields of `*T`
      handle variables; `checked_ref_is_valid`/`checked_ref_get`/
      `checked_ref_try_get` checking owner generation via inline
      `__lace_owner_handle_alive`; literals and `_owner`/`_target` gated to
      `unchecked`) for escaping handle interior references; and `Vec_View[T]`
      (positional half-open `[start, end)` view over `Vec[T]` in `prelude.lace`
      resolving through the live descriptor; `vec_view`, `vec_view_size`,
      `vec_view_is_valid`, `vec_view_get`, `vec_view_try_get`; literals and
      `_owner`/`_start`/`_len` gated to `unchecked`) for owner-checked Vec views
      that survive reallocation. Neither is registered as a static borrow
      loan, so they can escape scopes safely and fail closed after owner
      release/arena exit/pool recycle/vector free. (Named `Vec_View[T]` rather
      than `Checked_Slice[T]` so `[]T` remains the normal slice spelling.)
- [ ] Deferred (next borrow/memory phases): first-class `Pool` values beyond
      scoped blocks, non-null/nullable pointer split, slice provenance through
      arbitrary aggregate returns/fields, and opaque representation compaction.

### Phase B — Type-level data safety
- [ ] Constrained range subtypes, distinct types, modular types.
- [ ] Non-null `*T` + explicit nullable form; typed failure via
      `Option`/`Result`/choice types. (Phase A.5: `*T` is nullable opaque safe
      access value with runtime borrow/handle/arena checks; `new T` returns
      zero/default initialized `*T`; `raw_ptr[T]` is the raw pointer type.)
- [x] Fat slices `[]T` with checked indexing and half-open slicing over
      fixed arrays, `Vec[T]`, and slices: non-escaping slices are statically
      loan-checked (scope/return/Vec-mutation liveness) and lower to lean
      `(data, length)` views, with `Vec_View[T]` providing opt-in runtime
      descriptor validation for escaping Vec views. Index types remain open
      (tracked under Priority 2 index-type decision).
- [ ] Immutable-by-default bindings.
- [ ] Enforced exhaustive `match` and safe choice access.

### Phase C — Deterministic memory and pools
- [ ] Pool/allocator interface; grow `src/memory.lace` into a debug allocator.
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
in Lace. The initial process/builder subset is implemented; build profiles,
sanitizer policy, caching, and broader filesystem/toolchain abstraction remain
deferred. Keep the minimal first version intentionally small; no package
manager or dependency fetching initially.

Prerequisites:
- [x] Emit-C-only compiler mode (`--emit-c`), allowing the build library to own
      C compiler and linker invocation.
- [ ] Additional compiler/profile flags (`Debug`/`ReleaseSafe`/`ReleaseFast`
      or equivalent), aligned with Phase A safety-check lowering.
- [ ] Debug sanitizer flags (ASan/UBSan/stack protector), allocator
      poisoning/leak/double-free detection plan, and profile switch policy
      (moved here from Priority 2; checks remain on by default and any explicit
      suppression must keep defined behavior).
- [x] `std/process` helpers for argument-array process execution, normalized
      exit statuses, process arguments/environment, and recursive compiler
      selection through `LACE`.
- [ ] Additional filesystem/cwd helpers, directory creation/copy abstractions,
      and output capture.

Minimal build system:
- [x] `lace build.lace` convention that compiles and runs `build.lace` using the
      compiler itself (no separate subcommand required).
- [x] `std/builder` module with a simple target API: output path, main source,
      module include directories (`-I`), Lace/C compiler selection, C flags and
      sources, library directories/libraries, link flags, and run arguments.
- [x] `build.lace` for the Lace compiler itself, producing `.build/lace` and
      supporting `--test`; bootstrap seed script remains for clean-checkout
      bootstrap.

Later build features (only when needed):
- [ ] Multiple targets and test targets (`build test`), run convenience
      (`lace run`), incremental/timestamp-based rebuilds.
- [ ] Cross-compilation, install rules, and output capture/toolchain abstraction.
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
