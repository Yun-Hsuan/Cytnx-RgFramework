---
name: craft-seam-heuristics
description: "Advisory prior (0 FATAL_ERR) for seams, binding time, and control-flow shape. Load when drafting a Cursor plan that decomposes implementation structure (seams, binding time, variation axes, dispatch hubs), and again when writing or revising impl/ control flow, vendor slots, routers, or fallbacks. Planning also reads craft-baseline-alignment at the same rank. During planning apply the four structural axioms; treat the two style heuristics as bans on invented defaults and on unnamed branch ladders for a hub. During implementation follow seams already recorded in the plan and apply the style heuristics. Do not load for a contract-only census of .prg, .rg, or .trg. Yields to the RFC 1.9 constitution, an explicit architect override, a decision already written in the plan, and trivial local clarity. Seam freedom does not rewrite observable semantics or drop the baseline performance floor. A craft seam is an implementation slot, not a PORT, a Connector Plane, or a new site role. JIT alias: seam."
---

# Craft seam heuristics

Scope: universal implementation craft, language- and domain-agnostic, inside negative-space freedom (Sec. 1.0 axiom 0).

Modality: advisory prior. This skill emits 0 FATAL_ERR. It does not add a site role, an edge_kind, a contract key, or a Layer 1 noun.

## When this skill is open

Two windows, one file.

```text
Plan / planning harness
  Load the whole skill.
  Planning also reads craft-baseline-alignment at the same rank.
  Apply section 1 (four structural axioms).
  Section 2 is only a ban: name the control surface of a hub;
  do not invent a default the human did not specify.

impl/ write or revise of control flow, vendor slots, routers, fallbacks
  Load again.
  Section 1 follows the decision already written in the plan
  (the plan or an explicit architect override wins).
  Section 2 (control-surface reification, fail-loud) is the active prior.

Contract-only census of [[sites]], .rg, or .trg schema
  Do not load this skill. Load the Part 3 paradigm skills instead.
```

The harness here is the Cursor planning turn. It is not a `test/e2e` harness.

## Yield order

Apply the prior only after the earlier items are silent:

1. RFC 1.9 constitution (`rg-01`, `rg-02`, `rg-03`) and authorized contracts.
2. An explicit architect override.
3. A decision already written in the plan.
4. Trivial local clarity.
5. This prior.

## Same rank as baseline alignment

`craft-baseline-alignment` is the same rank as this skill. Neither outranks the other. This skill governs form: decomposition, seams, binding time, and control-flow shape. Baseline alignment governs observable semantics, row-major layout, the optimization floor, and daylight verification.

Seam freedom still allows `SITE` / `PORT` / `ADAPTER`, CKA naming, dispatch seams, and Arena provisioning to decompose. That freedom does not rewrite observable semantics or drop the baseline performance floor.

## Noun binding

A craft seam is an implementation slot. Invariants and opaque tokens cross an interface into a concrete realization. It is not a new Layer 1 noun.

- Do not add a site `role`.
- Do not add an `edge_kind`.
- Do not write a craft seam as a `PORT` or as a Connector Plane.
- Choose a binding time (`t_compile`, `t_link`, `t_init`, `t_runtime`) only inside an already lawful site, or on an already registered PORT or connector boundary.
- Keep a thin seam at `|Realization| = 1` only when that axis is extensible. If the architect or the plan says the axis is closed, yield.

## 0. Premise (shortcut mitigation)

Unconstrained generation drifts toward immediate syntactic shortcuts (`P(Shortcut) -> 1`): fusing extensible mechanics inline when `|R| = 1`, assuming flat `1 -> 1` terminal interfaces, stacking `O(prod |A_i|)` branch ladders, and masking unhandled states with arbitrary defaults. These four axioms and two style heuristics are a first-pass prior. They cut rewrite loops without premature over-engineering.

## 1. Structural axioms (variation and decomposition)

Let an entity `E` hold an invariant core `I` across `k` independent axes of variation `A_1, ..., A_k`.

1. **Degree-of-freedom factorization and provenance parity (seam preservation).**
   `State(E) = I x prod_i tau(A_i)`, where `I` intersect `Realization(A_i)` is empty, and `Tier(r_custom) == Tier(r_external)`.
   Core structures hold only invariants (`I`) and opaque tokens or keys (`tau`). They cross into a concrete realization only through a seam. An in-tree custom implementation shares the same slot behind a seam as an external vendor. Preserve a thin seam even when `|Realization(A_i)| = 1` whenever `A_i` is extensible.

2. **Explicit binding-time stratification.**
   For every `Seam(A_i)`, `B(A_i)` is one of `{t_compile, t_link, t_init, t_runtime}`. An unexamined `t_write` hardcode is not a binding time.
   Select the binding time by weighing switch frequency against call overhead. Hybrid stratification is preferred: outer binding `t_runtime`, inner binding `t_compile`, so outer control stays unified and inner execution stays zero-overhead.

3. **Recursive subspace viability (non-terminal seams).**
   `Seam(A_i) : (I, tau_i) -> H_i,r`, where `H_i,r` is either a flat leaf or `(I' x prod_j Seam'(A'_i,j))`.
   A seam is a subspace entry, not a forced dead-end leaf. A simple branch may terminate flat. A branch that couples distinct lifecycles (allocation, staging, async scheduling, transport) keeps the right to expand into an internal multi-layer sub-architecture without leaking upward.

4. **Orthogonal axis peeling and cross-dispatch.**
   `F(a_1..a_k) = Omega_fast(a_1..a_k)` when the tuple is in `K_spec`, otherwise `(D_Ak o ... o D_A1)(a_1..a_k)`.
   Collapse complexity from `O(prod |A_i|)` to `O(sum |A_i| + |K_spec|)`. Give each axis one control surface that peels its own degree of freedom and cross-dispatches downstream. Register genuine multi-axis coupling only as an explicit composite-key fast path (`Omega_fast`).

## 2. Control-flow style heuristics (local craft)

During planning, section 2 is a ban. During implementation, it is the active prior.

1. **Control-surface reification over branch ladders.**
   `Hub(V)` prefers an explicit relation `M : K -> Target` over nested `If | Switch | CASE` ladders.
   Keep a coordination hub declarative. Reify routing into a paradigm-native surface (dispatch table, registry map, staging projection, state router). Reserve inline `if/else` for closed, low-arity local guards.

2. **Fail-loud exhaustiveness (no speculative defaults).**
   Absent an explicit human fallback spec, for every `k` not in `K_valid`, `M(k)` goes to an explicit bottom. It does not become an arbitrary value.
   Unless the human asked for a fallback, or a true domain-invariant default already exists, omit a fabricated `default:` branch and omit placeholder fallback values. Use a static exhaustiveness check or an immediate boundary fault so an unmapped state does not silently corrupt later execution.
