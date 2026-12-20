# Learning Roadmap: Type Theory for the lace Compiler

A progression of type-theory topics, each tied back to a concrete piece of the
lace compiler so the theory can be grounded in code that already exists.

---

## Level 0 — Grounding: what already exists, formally

Name what's in `lace/ast.lace` in academic terms so later material has anchors:

- The `Type` choice (`lace/ast.lace:84`) is a **sum type / ADT**; `match` on it is
  **elimination of a sum**.
- `Type_Unknown{resolved, type_}` (`lace/ast.lace:28`) is a **type variable** in an
  imperative mutation form.
- `Scope.map` + `parent_scope` is a **lexical environment** (named, rather than
  de Bruijn-indexed — fine).
- `*Type` (recursion through pointers) is an **isorecursive type** in practice.
- `check_types` (`lace/static_analysis.lace:119`) is **structural type equality**
  (currently incomplete: `Type_Choice` short-circuits to `true`, proc args are
  ignored).

Reading: **TAPL ch. 8–9** (the simply typed lambda calculus — the vocabulary
everything builds on). This is the single most important chapter to actually
work through: typing rules, `⊢`, context `Γ`, term/type formation.

---

## Level 1 — Soundness theory (what a type system is *for*)

Before extending the system, know how to prove it isn't nonsense:

- **Progress + preservation** (TAPL ch. 8.3): the two theorems that define type
  safety. Preservation: "evaluating a well-typed term stays well-typed."
  Progress: "a closed well-typed term isn't stuck."
- **Canonical forms lemma**: what values of each type *must* look like — this is
  why `match` arms correspond exactly to the variants of a choice.
- Read **TAPL ch. 8–9** and the "Type Systems" chapter of
  **Software Foundations** (softwarefoundations.cis.upenn.edu/lf-current/) —
  a gentle formalization in Coq.

Tie-in: the exhaustive `match t := x { Type_Builtin => ... }` arms are the
*canonical forms argument* in action. Being able to express "match covers all
variants" as a theorem is what it means to understand soundness.

---

## Level 2 — Inference & unification (the big one)

This is where the `Type_Unknown`/`:=` inference becomes *real*:

- **Type variables, substitutions, MGU (most general unifier), occurs check.**
  `check_types` becomes `unify(t1, t2, subst)`. The occurs check prevents
  `a = *a` infinite types.
- **Hindley-Milner / Damas-Milner**: constraint generation + constraint solving
  + **generalization** (let-polymorphism). Key papers: *A Theory of Type
  Polymorphism in Programming* (Milner 1978); the **Damas-Milner** system
  (TAPL ch. 22–23, the canonical reference).
- **Principal types**: the guarantee that inference finds the most general type.
- Read TAPL ch. 22 (type reconstruction) + ch. 23 (HM). Practice in *lace
  itself*: rewrite `match_expression` to emit constraints, then write `unify`.

Tie-in: `sa_walk_var_decl` only fills `Type_Unknown` from the RHS once
(`lace/static_analysis.lace:279`). HM replaces this with a two-phase pass —
collect constraints everywhere, then solve — exactly what's needed for
`x := []int{...}` and `Binary_Node` inference (currently `todo`).

---

## Level 3 — Parametric polymorphism (System F) + kinding

- **System F** (polymorphic lambda calculus): type abstraction `Λα. e`, type
  application. TAPL ch. 23.
- **Kinds**: `Type`, `Type → Type` (a kind checker for type-level expressions).
  TAPL ch. 29.
- The theory behind `stack<T>` — extend `Type` with `ForAll(vars, body)` and
  unify type applications. Rank-1 is all that's needed (TAPL covers rank-2 in
  ch. 23.8; full higher-rank is beyond HM).

---

## Level 4 — Subtyping & variance

- **Width/depth subtyping**, the subsumption rule
  `Γ ⊢ e : T  T <: U → Γ ⊢ e : U`.
- **Variance**: covariant (`*T`), contravariant (proc args), invariant (`[N]T`
  mutable). TAPL ch. 15.
- **Soundness of subtyping**: preservation still holds when subtyping + "upcast"
  at runtime is fine because the subtype has no *more* capabilities than the
  supertype lacks.

Tie-in: the manual `ret._1 = t; ret._tag = 1` coercion
(`lace/static_analysis.lace:37`) is a *nontrivial coercion*, not plain subtyping —
choosing which variant a value becomes. Subtyping theory is what lets the type
system do this instead of the programmer.

---

## Level 5 — Recursive, existential, and refinement types

- **Recursive types**: `μ`, iso- vs equi-recursive, `fold`/`unfold`. TAPL ch. 20.
- **Existentials**: `∃α. τ` — abstract data types, closures, modules. TAPL ch. 24.
- **Refinement types**: `{x:int | x > 0}`, dependent pairs/sums — `string{length,
  ptr}` is a Σ-pair. TAPL ch. 9.4 + *Refinement Types for ML* (Freeman &
  Pfenning 1991).

---

## Level 6 — Substructural & linear types

- **Linear logic** basics, **affine types**, **ownership/borrowing**.
- The theory underpinning Rust's borrow checker: `borrowck`, regions, `move`
  semantics.
- Canonical reading: *Linear Logic* (Girard 1987, heavy) → *Linear Types Can
  Change the World!* (Wadler 1990) for the intuition.
- What the manual `array_free` world needs if memory safety should be enforced
  by the compiler.

---

## Level 7 — The frontier (curiosity, not near-term)

- **Dependent types**: Π-types, path equality, HoTT. *Software Foundations* +
  *Programming in Lean* (lean-lang.org/functional_programming_in_lean).
- **Gradual typing** (Siek & Taha): `dynamic` + blame tracking.
- **Type classes / traits**: elaboration to dictionaries, coherence. *How to
  make ad-hoc polymorphism less ad hoc* (Wadler & Blott 1989).
- **Row polymorphism**: extensible records without nominal overhead.

---

## The one exercise that beats all reading

**Reimplement HM unification in lace:**

1. Add a real type-variable node to `Type` (replacing the single global
   `Type_Unknown`).
2. Write `unify(a, b, subst) -> bool` with occurs check.
3. Add a constraint-collection pass over expressions.
4. Generalize at `let`/`:=` boundaries.

This internalizes substitution, MGU, occurs check, and generalization faster
than a month of TAPL. The payoff ties into the bootstrap too: `Type` itself
stops needing hand-coded `kind` sentinels.

---

## Suggested feature sequence (after the self-hosting work)

None of the above is needed for the current self-hosting goal (that needs
choice/dynamic-array/`match` codegen — see `plan.md`). Post-bootstrap, the
highest value-to-effort order is:

1. **Generics + unification** — biggest language payoff, directly simplifies
   the compiler's own source (12 hand-rolled dynamic-array element types).
2. **Exhaustiveness-checked pattern matching** — choice types are the perfect
   vehicle; see Maranget, *Compiling Pattern Matching to Good Decision Trees*
   (2008).
3. **Subtyping/variance** — cleans up the manual tag hacks.
4. **Ownership/linear types** — fixes the memory-safety story.

**Primary reference:** Pierce, *Types and Programming Languages* (TAPL) —
ch. 8–9, 15, 20, 22–24, 29–30.
