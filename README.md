# Lace

Lace is a systems programming language and toolchain for safe software without a garbage collector or lifetime syntax.

It compiles to C and is written in itself.

[Why Lace](#why-lace) | [Language tour](#language-tour) | [Build from source](#building-the-compiler) | [Samples](#samples)

```lace
main: proc() {
    nums: Vec[i32] = vec_new(i32)
    defer vec_free(nums)            // runs when main returns

    vec_append(nums, 10)
    vec_append(nums, 20)
    vec_append(nums, 30)

    view: []i32 = nums[0:2]         // borrows nums, does not copy it
    view[1] = 99                    // writes through to nums[1]
    println(view[1], " ", nums[1])
}
```

Save this as `main.lace` in the repository root. Build the Lace compiler from its committed C seed with `make`, then compile and run your program:

```sh
make
./lace main.lace -o app && ./app
```

Output:

```text
99 99
```

## Why Lace

### Borrows without lifetime parameters

`&x` borrows a local value and `[]T` borrows an array, vector, or another slice. Borrows that stay local compile to ordinary C pointers with no runtime scope tokens. Return a local borrow from its owner's scope, or grow a `Vec` while a slice into it is still being read, and compilation stops before the C compiler runs:

```lace
main: proc() {
    v: Vec[i32] = vec_new(i32)
    vec_append(v, 10)
    s: []i32 = v[0:1]
    vec_append(v, 20)
    println(s[0])
}
```

```text
main.lace:5:16:
Compile error: cannot mutate vector while borrow is live
3 |     vec_append(v, 10)
4 |     s: []i32 = v[0:1]
5 |     vec_append(v, 20)
  |                ^
6 |     println(s[0])
7 | }
```

Once `s` is no longer read, appending to `v` is allowed again. The compiler tracks the last use of each loan rather than locking a borrow until the end of the block.

### Errors stop the program instead of corrupting it

Array, slice, vector, and string indexing check bounds. Integer arithmetic, casts, division, and shifts check for overflow and bad operands. Constant expressions with overflow or out of range indices fail during compilation, while runtime failures print a message with source lines to stderr and exit with code 101.

```lace
main: proc() {
    a: i32 = 2147483647
    b: i32 = 1
    c := a + b
    println(c)
}
```

```text
main.lace:4:
Runtime error: integer addition overflowed
2 |     a: i32 = 2147483647
3 |     b: i32 = 1
4 |     c := a + b
5 |     println(c)
6 | }
```

Handles, vectors, and dynamic strings carry generation counters, so copies of a freed handle trap instead of reading freed memory. All checks stay on in every build mode, including `--release`, which only changes C optimization flags.

### Memory on your terms

Heap handles from `new T` are released with `release(h)` or with `defer`. Arenas reclaim handles, vectors, and strings created in them all at once. Scoped pools recycle slots of one type while keeping stale handles invalid. Nothing runs a tracing collector, and there are no hidden destructors.

For a larger program that manages memory in safe Lace, see [samples/hashmap.lace](samples/hashmap.lace), a generic hash map with copied string keys, tombstone deletion, and resizing. It has no `unchecked` blocks.

### Exhaustive `match` on choice types

A `choice` type is a tagged union whose variants are named structs. `match` binds the payload of the matching variant and must cover every variant at compile time, so forgetting an arm is an error.

```lace
Ident: type struct { name: string }
Number: type struct { value: i32 }
Symbol: type struct { text: string }
Token: type choice { Ident, Number, Symbol }

print_token: proc(t: Token) {
    match v := t {
        Ident => { println("ident  ", v.name) }
        Number => { println("number ", v.value) }
        Symbol => { println("symbol ", v.text) }
    }
}

main: proc() {
    // three different variants stored in one fixed array
    tokens: [3]Token = [
        Token{ Ident{ "count" } },
        Token{ Number{ 42 } },
        Token{ Symbol{ "+" } },
    ]
    for i: u64 = 0; i < tokens[:].length; i = i + 1 {
        print_token(tokens[i])
    }
}
```

Output:

```text
ident  count
number 42
symbol +
```

## Things Lace deliberately does not have

* No garbage collector.
* No lifetime parameters in function signatures.
* No uninitialized local variables.
* No silent integer overflow, even for unsigned types.
* No `printf` format strings in safe code.
* No raw pointer arithmetic outside `unchecked`.

> Lace is not at 1.0 yet. Syntax and APIs can still change.

## Building the compiler

You need a C compiler (`cc`) and a Unix shell. `make` is optional, and the tests only need Python 3 with no extra packages. Generated code uses GNU C extensions such as `__typeof__` and statement expressions inside its check macros, so use GCC or Clang (or a compatible `cc`) with `-std=c99 -fno-builtin`. Runtime process calls use POSIX APIs.

Compile the committed C seed directly, or run `make` (which does the same thing and writes `./lace`):

```sh
cc -std=c99 -fno-builtin -g bootstrap/lace.c -o lace
# or: make
```

Compile and run a program from the repository root so the compiler finds `src/` for the implicit `core` prelude:

```sh
./lace -o /tmp/tour samples/tour.lace
/tmp/tour
```

By default `lace FILE.lace` writes `out.c` and `out` in the current directory. `-o NAME` writes `NAME` and `NAME.c`. Pass `--emit-c` to write C without running `cc`, or pass `--cc-flag`, `-l`, and `-L` flags to control linking.

Verify the bootstrap fixed point with `./scripts/bootstrap.sh` (or `make bootstrap`). It builds the seed and compiles the Lace sources three times in a temporary directory, checking that stage 2 and stage 3 emit identical C and that it matches `bootstrap/lace.c`. After changing `src/*.lace`, refresh the seed with `./scripts/bootstrap.sh --update`.

Run the program test suite with `python3 tests/run.py` (or `make test`, which builds `./lace` first). Pass `--filter TEXT` to run matching case names, `--compiler ./lace` to test an existing binary, and `--show-output` to print program output diffs.

## Language tour

[samples/tour.lace](samples/tour.lace) is the short canonical tour, and `tests/run.py` compiles and runs it. The sections below cover the current surface.

### Bindings, types, and semicolons

Write `name: Type = value` with an explicit type or `name := value` to infer it. Primitive types are `u8` through `u64`, `i8` through `i64` (`int` is an alias for `i32`), `bool`, `void_ptr`, `string`, and `Arena`. There are no floating point types yet. Character literals like `'h'` are single byte values.

Bare integer literals have type `i64` before context converts them, and assignments convert integers to the declared target type, so `x: i32 = 42` works. Implicit integer conversions still exist. `0` is nil for pointers. Use `cast(T)x` for an explicit checked conversion, such as `cast(u8)x`.

Semicolons are inserted at newlines after identifiers, literals, `return`, `break`, `continue`, `.*`, and closing delimiters. Semicolon free code is normal. Keep `} else {` on one line, and use explicit `;` between statements on the same line or inside classic `for` headers. Multiline parameter, argument, and literal lists allow trailing commas.

### Procedures, control flow, and `defer`

Procedures are `name: proc(arg: T) -> R { ... }`. Omit `-> R` when nothing is returned. Loops use `for init; cond; post { ... }` or `for cond { ... }` (or `for true { ... }`). `if`/`else`, `break`, and `continue` work as usual, and `i += 1` is supported (`++` is not).

`defer expr` runs in reverse order when the current block exits by falling through, `return`, `break`, or `continue`. The expression is evaluated at cleanup time, so do not reassign a variable a deferred call depends on.

Trailing parameters can have defaults, like `factor: i32 = 2`. Calling a procedure that returns a non-`void` value as a bare statement warns on stderr. Use `_ = call(...)` to discard a result explicitly. `_` cannot be read or declared with `:=`.

```lace
scale: proc(value: i32, factor: i32 = 2) -> i32 {
    return value * factor
}

main: proc() {
    defer println("cleanup 1")
    defer println("cleanup 2")

    total: i32 = 0
    for i: i32 = 1; i <= 4; i = i + 1 {
        if i == 2 {
            continue
        }
        total = total + scale(i, 1)
    }

    n: i32 = 3
    for n > 0 {
        n = n - 1
    }

    _ = scale(10, 4)
    println("total=", total, " n=", n, " scale(5)=", scale(5))
}
```

Warnings never fail compilation. Void procedures, builtins, `@extern` calls, `core` internals, and calls in `unchecked` code do not warn.

### Structs and generics

Structs use `type struct` and positional literals like `Point{ 3, 4 }`. Omitted fields are default initialized unless their type cannot be zero initialized, such as `Arena`. Omitted choice fields get an invalid tag that traps if matched before assignment.

```lace
Box: type struct[T] {
    value: T
}

make_box: proc[T](v: T) -> Box[T] {
    return Box[T]{ v }
}

main: proc() {
    n: i32 = 42
    a := make_box(n)
    b: Box[string] = Box[string]{ "hi" }
    println(a.value, " ", b.value)
}
```

Generic procedures infer type arguments at call sites. Generic structs need explicit type arguments in types and literals (`Box[i32]{ 1 }`), and nested forms like `Pair[Box[i32], string]` work. Generic choices are not supported yet. Structs can point to themselves through `*Node` or `*Node[T]`.

### Choice types and `match`

The [choice example above](#exhaustive-match-on-choice-types) shows the syntax: construct a value as `Token{ Number{ 42 } }` and handle variants with `match v := subject`. Duplicate or unknown arms and wildcard `_` arms are errors. `match` also works on a `*T` pointer to a choice value, checking that the handle is valid before running an arm.

Choice values start with an invalid tag until assigned a variant, so matching an unassigned choice traps with `choice value is uninitialized or has an invalid tag`. Reading choice tags or union fields directly requires `unchecked`.

### Variadic procedures and printing

A final parameter `args: ...` collects the remaining arguments into a compiler generated choice type. In the body, `array_size(args)` gives the count and `args[i]` gives an element. Match arms bind values by value, and every type passed at any call site must have an arm.

```lace
Point: type struct {
    x: i32
    y: i32
}

show: proc(tag: string, args: ...) {
    println("[", tag, "]")
    for i: i32 = 0; i < array_size(args); i = i + 1 {
        match v := args[i] {
            i32 => { println("i32: ", v) }
            i64 => { println("i64: ", v) }
            string => { println("string: ", v) }
            Point => { println("point: ", v.x, ", ", v.y) }
        }
    }
}

main: proc() {
    n: i32 = 34
    p: Point = Point{ 7, 9 }
    show("mixed", n, "hello", 12)
    show("point", p)
    show("empty")
}
```

The `i64` arm is needed for the literal `12` while `n` uses `i32`. Supported variadic types are builtin integers, `bool`, `string`, `void_ptr`, and named types. Pointers and arrays cannot be passed to `...`, and `args` cannot be sliced. Variadic procedures must have a body and cannot be generic.

`print`, `println`, and `eprintln` use variadic arguments. They print integers, booleans, and strings with no separator (`println` adds a newline) and format into a `String_Builder` before writing. Custom structs passed to `print` fail its exhaustiveness check. A `u8` prints as a decimal byte value, so `'H'` prints as `72`.

### Fixed arrays, `Vec[T]`, and slices

Fixed arrays are written `[N]T` with literals like `[1, 2, 3]`. Uninitialized arrays are zeroed, and indexing has bounds checks. Fixed arrays do not support `.length`, and `array_size` is for vectors, so write `arr[:]` when you want a slice with `.length`.

`Vec[T]` is a growable vector handle (`[+]T` is shorthand for the same type). Create one with `vec_new(T)`, then use `vec_append(v, x)`, `vec_insert(v, value, index)`, `vec_resize(v, len)`, `vec_size(v)`, and `vec_free(v)`. Legacy `array_*` names remain as aliases for the `vec_*` functions. Copies of a `Vec` share one descriptor, so appends through one handle are visible through all copies and reallocation is safe. `vec_free` invalidates every copy and makes double frees or stale reads trap.

Vectors created in an active arena are reclaimed when that arena is released. Vectors created in a `Pool[T]` block belong to the surrounding arena or the heap, not the pool. First class vector literals are not implemented, and fixed arrays as struct fields still have code generation limits.

Slices `[]T` view a fixed array, a `Vec[T]`, or another slice without copying. Use `x[a:b]`, `x[:]`, `x[a:]`, `x[:b]`, or `slice(x)`, `slice(x, start)`, `slice(x, start, end)`. Ranges are half open `[start, end)`. A slice has `.length` and bounds checked reads and writes `s[i]`, and writes go through to the backing storage.

```lace
main: proc() {
    values: Vec[i32] = vec_new(i32)
    vec_append(values, 10)
    vec_append(values, 20)
    vec_insert(values, 15, 1)
    println(vec_size(values), " ", values[0], " ", values[1], " ", values[2])

    alias: Vec[i32] = values
    vec_append(values, 30)
    vs: []i32 = alias[0:3]
    println("slice: ", vs[0], " ", vs[1], " ", vs[2], " len=", vs.length)
    println("tail len: ", values[3:].length, " head len: ", values[:2].length)
    println("slice start len: ", slice(values, 2).length, " slice range len: ", slice(values, 1, 3).length)

    values[3] = 31
    vec_free(values)
}
```

Slices lower to a C struct holding a data pointer and a length, with inline bounds and range checks and no scope tokens. The compiler tracks their loans: a slice of local storage cannot escape its owner's scope or be returned from `main`, and you cannot mutate, resize, or free a `Vec` while a slice loan on it is live (last use liveness applies, as shown above). Loan provenance is not currently tracked through struct field reads like `s := bag.items` or struct wrapped returns like `return Bag{s}`. Use `Vec_View[T]` when a view needs to escape.

### Strings, builders, and files

`string` is an immutable byte sequence. `.length` is the byte length and `s[i]` returns a checked `u8` byte, not a Unicode code point. Literals decode `\n`, `\t`, `\r`, `\0`, `\\`, `\'`, and `\"`. String literals and zero initialized strings point at static bytes. Dynamically created strings use descriptors on the heap or in an arena, and copies share the bytes. `string_free(s)` invalidates every copy of a dynamic string. Calling it on a literal does nothing. Stale reads or double frees trap.

Safe string helpers in `core` include `string_copy(s)`, `string_slice(s, from, to)` (copies bytes, clamping bounds and returning `""` for an empty range), `string_concat(a, b)`, `string_equal(a, b)` (also named `strcmp`), `string_starts_with(s, p)`, `string_ends_with(s, suffix)`, and `is_valid_utf8(s)`. `string_from_bytes(v)` copies a `Vec[u8]` into a string, and `string_to_bytes(s)` copies a string into a new `Vec[u8]`. Strings returned by these allocating helpers need `string_free` or an arena. Reading `.ptr` or writing `string{ ... }` requires `unchecked`.

`String_Builder` appends bytes with `sb_new()`, `sb_push`, `sb_push_string` (or `sb_push_str`), `sb_append_bytes`, `sb_push_int`/`sb_push_i64`, `sb_push_u64`, and `sb_push_bool`. Use `sb_clear` to reuse a builder, `sb_to_string` to get an independent string copy, and `sb_free` to free the backing vector.

```lace
main: proc() {
    sb: String_Builder = sb_new()
    defer sb_free(sb)
    sb_push_str(sb, "Hello")
    sb_push(sb, ' ')
    sb_push_int(sb, 42)

    s: string = sb_to_string(sb)
    defer string_free(s)
    greeting: string = string_concat(s, "!")
    defer string_free(greeting)

    sub: string = string_slice(greeting, 0, 5)
    defer string_free(sub)

    bytes: Vec[u8] = string_to_bytes(sub)
    defer vec_free(bytes)
    again: string = string_from_bytes(bytes)
    defer string_free(again)

    println(greeting, " len=", greeting.length, " b0=", greeting[0])
    println(string_equal(sub, again), " ", string_starts_with(greeting, "Hello"), " ", string_ends_with(greeting, "!"), " ", is_valid_utf8(greeting))
}
```

Safe file helpers in `core` panic on open failure and clean up with `defer`. `read_file_to_string(path)` (or `read_file_string(path)`) returns a string and `read_file_bytes(path)` returns a `Vec[u8]`. On writes, content comes first: `write_string_to_file(content, filename)`, `write_file_bytes(data, filename)`, and `write_string_builder_to_file(sb, filename)`.

### Pointers, borrows, and release

`*T` is the safe access type: a borrow, heap handle, arena handle, or pool handle. It is currently nullable, with `0` as nil. Reading through nil traps at runtime (nonnullable pointers are planned). `*T` values use `.` for field access and `p.*` for dereference.

`raw_ptr[T]` is a plain C pointer for FFI and raw memory code. Its dereference, indexing, arithmetic, and unchecked casts require `unchecked`. `void_ptr` is untyped pointer storage for C interfaces.

* `new T` allocates and zero initializes a `T` (panicking on out of memory). It draws from the innermost matching `Pool[T]`, then active arena, then heap.
* `&x` borrows a local and `&p.field` borrows a field. You cannot return a local borrow, store it past its owner's lifetime, `release` it, or mutate or free an owner while a loan on it is still live.
* `release(h)` releases heap handles and individual pool handles, invalidating all copies. Releasing nil, a borrow, an arena object, or an already freed handle traps at runtime. Arena objects are released with their arena.

```lace
swap: proc(a: *i32, b: *i32) {
    tmp: i32 = a.*
    a.* = b.*
    b.* = tmp
}

main: proc() {
    x: i32 = 10
    y: i32 = 25
    swap(&x, &y)
    println(x, " ", y)
}
```

Proven borrows of locals and call scoped parameters, including chains of wrappers that only forward borrows, lower to plain C `T*` pointers and dereferences with no runtime checks. Borrows that cannot be proven (for example `&n.value` through a heap handle, or parameters called with both borrows and handles) use the checked handle representation with runtime scope tokens, which is currently two machine words. The compiler also elides some handle checks on fresh local allocations.

`handle_analysis.lace` catches simple double releases at compile time with a `Note:` pointing to the earlier release. Releases hidden behind procedure calls fall back to runtime checks that exit with code 101.

### Arenas and typed pools

`Arena` cannot be zero initialized and must be assigned before use (definite initialization is checked across branches, returns, `match` arms, loops, and `defer`).

```lace
Node: type struct {
    value: i32
}

main: proc() {
    scratch: Arena = arena_new()
    with arena scratch {
        p: *Node = new Node
        p.value = 7
        println("arena p=", p.value)
    }
    release(scratch)

    arena temp {
        q: *Node = new Node
        q.value = 8
        v: Vec[i32] = vec_new(i32)
        vec_append(v, 99)
        println("lexical q=", q.value, " v0=", v[0])
    }

    nodes: Pool[Node] {
        a: *Node = new Node
        a.value = 10
        release(a)
        b: *Node = new Node
        b.value = 20
        println("pool b=", b.value)
    }
}
```

`arena name { ... }` binds `name` and activates it for `new` in the block and called functions, releasing it on every exit path. Any handle that escaped the block becomes stale. `arena_new()` creates a first class `Arena` you can pass around, `with arena a { ... }` activates it without owning it, and `release(a)` releases it (releasing an active or already released arena traps).

`nodes: Pool[Node] { ... }` creates a scoped typed pool with no keyword. `release(a)` recycles one slot immediately and bumps its generation, so old handles become stale and `new Node` can reuse the slot. Exiting the block releases the whole pool and invalidates remaining handles. Pool values themselves are not yet first class values.

### Views that can escape

`Checked_Ref[T]` and `Vec_View[T]` are read only views that can be returned or stored because owner checks run on each read instead of tracking a static loan. Their literals and internal fields require `unchecked`.

```lace
Point: type struct {
    x: i32
    y: i32
}

main: proc() {
    p: *Point = new Point
    p.x = 5
    r := checked_ref(p, p.x)
    println("ref valid=", checked_ref_is_valid(r), " value=", checked_ref_get(r))
    release(p)
    out: i32 = 0
    println("after release valid=", checked_ref_is_valid(r), " try_get=", checked_ref_try_get(r, &out))

    values: Vec[i32] = vec_new(i32)
    vec_append(values, 7)
    vec_append(values, 8)
    view := vec_view(values, 0, 2)
    vec_append(values, 9)
    println("view size=", vec_view_size(view), " second=", vec_view_get(view, 1), " valid=", vec_view_is_valid(view))
    vec_free(values)
    println("after vec_free valid=", vec_view_is_valid(view))
}
```

`checked_ref(owner, owner.field)` takes a direct field of a `*T` handle variable. Use `checked_ref_is_valid`, `checked_ref_get` (panics on invalid), or `checked_ref_try_get(r, &out)` (writes `out` and returns a `bool`).

`vec_view(v, start, end)` creates a positional view over `[start, end)`. Appends and reallocation keep it valid, insertion shifts positions, and shrinking below the span or freeing the vector invalidates it. Accessors are `vec_view_size`, `vec_view_is_valid`, `vec_view_get`, and `vec_view_try_get`.

### `unchecked`, `raw_ptr`, and C FFI

Use `unchecked { ... }` for a block or `name: @unchecked proc(...) -> R { ... }` for a trusted body behind a safe signature. Safe callers can call an `@unchecked` procedure without an `unchecked` block. That is how `core` wraps libc.

Inside `unchecked` code you can use `raw_ptr[T]` operations and unchecked casts, manual `malloc`/`calloc`/`realloc`/`free`, direct `@extern` calls (including C variadic functions such as `printf`), direct choice union field access, and `string.ptr` or `string{ ... }`. Compiling with `--forbid-unchecked` rejects `unchecked` blocks and `@unchecked` procedures outside `core`.

`@extern` uses the procedure name as the C symbol name (there is no rename attribute), so pick a C function `core` does not already declare:

```lace
labs: @extern proc(n: i64) -> i64

abs_long: @unchecked proc(n: i64) -> i64 {
    return labs(n)
}

main: proc() {
    n: i64 = 0 - 42
    result: i64 = 0
    unchecked {
        result = labs(n)
    }
    println(abs_long(n), " ", result)
}
```

In C, `u8` maps to `unsigned char`, `i32` to `int`, `u64` to `unsigned long`, `i64` to `long`, `void_ptr` to `void*`, and `raw_ptr[T]` to `T*`. `@static` emits `static` on procedures or typed variables, and `@const` emits `const` on a type (`LIMIT: @const i32 = 10`).

### Diagnostics helpers and directives

`#FILE` and `#LINE` expand to the source file name and line number. `core` provides `panic(msg, #FILE, #LINE)`, `assert(cond, msg, #FILE, #LINE)`, `todo(msg, #FILE, #LINE)`, and `unreachable(msg, #FILE, #LINE)`, all of which report to stderr and exit 101.

## Modules and imports

Use `import` at the top level of a file. Every file gets `core` implicitly (assembled from `src/runtime.lace` and `src/prelude.lace`), whose public helpers are available without qualification.

| form | effect |
|------|--------|
| `import foo` | namespace `foo`, used as `foo.symbol` |
| `import foo as f` | namespace `f`, used as `f.symbol` |
| `import foo: bar, baz` | imports `bar` and `baz` unqualified, does not bind `foo` |
| `import "rel/path.lace"` | path relative to importing file, namespace is file stem `path` |

Example using all four forms, with `main.lace` below and the imported files following:

```lace
import plain
import aliasmod as am
import selectmod: bonus
import "rel/deep_util.lace"

main: proc() {
    println(plain.base(), " ", am.value(), " ", bonus(), " ", deep_util.answer())
}
```

The other files in this example are:

* `plain.lace`: `base: proc() -> i32 { return 10 }`
* `aliasmod.lace`: `value: proc() -> i32 { return 20 }`
* `selectmod.lace`: `bonus: proc() -> i32 { return 3 }`
* `rel/deep_util.lace`: `answer: proc() -> i32 { return 9 }`

It prints `10 20 3 9`. Bare imports search `-I DIR` directories first, then `:` separated `LACE_PATH` entries, then the default roots (`.`, `src`, `std`, `stdlib`, `lib`) relative to the compiler's working directory.

Imports are acyclic (cycles are compile errors), loaded once per normalized path, and not transitive. Symbols from modules other than `core` get per module name prefixes in C. There are no visibility modifiers yet.

One legacy caveat: if a file contains `include "..."`, the compiler uses old textual include expansion for that compilation and skips both module rewriting and implicit `core`. The compiler's own `src/main.lace` uses `include` this way. New programs should use `import`.

## Samples

All files in `samples/` compile and run from the repository root:

```sh
./lace -o /tmp/map samples/hashmap.lace && /tmp/map
```

| sample | what it shows |
|--------|---------------|
| [tour.lace](samples/tour.lace) | syntax tour, also run by `tests/run.py` |
| [fib.lace](samples/fib.lace) | recursion and typed printing |
| [arr.lace](samples/arr.lace), [dynamic_arrays.lace](samples/dynamic_arrays.lace) | `[+]T` vectors with legacy `array_*` calls |
| [bubble_sort.lace](samples/bubble_sort.lace) | sorting a vector with bounds checks |
| [borrow_swap.lace](samples/borrow_swap.lace) | `&x` borrows lowered to plain C pointers |
| [linked_list.lace](samples/linked_list.lace) | `*Node` heap handles with `new`, `release`, and `defer` |
| [ast_arena.lace](samples/ast_arena.lace) | an AST built and evaluated in an arena |
| [slices_and_views.lace](samples/slices_and_views.lace) | `[]T` slices, `Checked_Ref`, and `Vec_View` |
| [hashmap.lace](samples/hashmap.lace) | generic hash map with owned string keys in safe Lace |

## Project layout and compiler design

```
src/         Lace compiler written in Lace
bootstrap/   Committed generated C seed (lace.c)
scripts/     bootstrap.sh fixed point verifier
samples/     Example programs
tests/       run.py and cases/ regression tests
archive/     Frozen Rust compiler (unused, do not build)
```

Compilation goes from Lace source to C, then through `cc` to a native binary. `src/main.lace` textually includes the compiler's own modules with `include`:

| file | role |
|------|------|
| `tokenize.lace` | lexer, escape decoding, semicolon insertion, legacy `include` |
| `ast.lace` | types, AST nodes, parser |
| `modules.lace` | `import` loading, dependency ordering, name mangling, `core` assembly |
| `static_analysis.lace` | type checking, generics, variadic choices, defaults |
| `init_analysis.lace` | definite initialization for `Arena` and aggregates |
| `handle_analysis.lace` | handle proofs and double release checks |
| `borrow_analysis.lace` | `&` and `[]T` loan checks and plain pointer proofs |
| `codegen.lace` | C output, inline checks, handle and arena runtime, `cc` invocation |
| `error.lace` | diagnostics with context, carets, and hints |

`src/hash.lace` and `src/memory.lace` are unfinished experiments and are not included by `src/main.lace`.

The implicit `core` prelude combines `src/runtime.lace` (libc bindings, panic helpers, memory and OS bridge) with `src/prelude.lace` (safe strings, `String_Builder`, `print`/`println`, file helpers, and the `Vec[T]` descriptor runtime). The vector runtime is Lace code in `prelude.lace`, and `codegen.lace` lowers vector syntax to calls to it.

The compiler's own strings, vectors, builders, lexer, and diagnostics use these safe prelude APIs. Its AST and state graph nodes still use `raw_ptr[T]` and `@unchecked` internally. The committed `bootstrap/lace.c` matches the C the compiler generates for itself. Full design notes and planned work live in [PLAN.md](PLAN.md) and [AGENTS.md](AGENTS.md).

## Design influences

Lace's safety direction draws on Ada's ideas about checked ranges, strong typing, contracts, and predictable runtime behavior. Those range, distinct type, modular type, and contract features are still future work rather than current syntax. The language is named after Ada Lovelace. Newline semicolon insertion follows Go, and variadic typed `print` and `println` follow Pascal's habit of printing values without format strings. Compiling through C keeps the toolchain small and makes linking existing C code straightforward.
