---
name: craft-baseline-alignment
description: "Project skill for baseline semantic parity, row-major layout, the optimization floor, and daylight verification. Load together with craft-seam-heuristics when drafting or revising a Cursor plan. Load again during implementation when the step meets an operator, indexing or permutation, contraction, symmetry or fermion algebra, solver, physics operator, backend kernel, row-major stride or view, or a parity test. Same rank as seam: seam governs form; this skill governs observable semantics, layout, performance floor, and verification. SITE, PORT, ADAPTER, CKA naming, dispatch seams, and Arena provisioning stay free to decompose. A contract-only census that does not touch those surfaces does not load it. Yields to the RFC 1.9 constitution. JIT alias: align."
---

# Craft baseline alignment

Scope: project skill for this repository. It is not an always-on rule.

Modality: advisory project skill. This skill emits 0 FATAL_ERR. It does not add a site role, an edge_kind, or a contract key.

## When this skill is open

Same rank as `craft-seam-heuristics`. Neither outranks the other. Seam governs form. This skill governs observable semantics, row-major layout, the optimization floor, and daylight verification. RFC 1.9 wins if either conflicts with the constitution.

```text
Plan / planning harness
  Load together with seam when drafting or revising a Cursor plan.

impl/ or test/ encounter
  Load when the step meets an operator, indexing or permutation,
  contraction, symmetry or fermion algebra, solver, physics operator,
  backend kernel, row-major stride or view, or a parity test.

Contract-only census that does not touch those surfaces
  Do not load this skill.
```

JIT alias: `align`. A todo tagged `[JIT: align]` or `[JIT: seam + align]` reads this file before acting.

## Form versus computation

`SITE` / `PORT` / `ADAPTER`, CKA naming, dispatch seams, and Arena provisioning stay free to decompose. The computational mandate applies to operators, symbols, and functions.

## 0. Channeling principle (decouple form, match semantics, optimize mechanics)

This Strangler Fig refactoring separates structural architecture from computational substance:

- **Architectural freedom.** Module decomposition (`SITE` / `PORT` / `ADAPTER`), CKA naming, dispatch seams, and memory provisioning (`Arena`, workspace pooling, `@P_ssot` handles) follow the new architecture freely.
- **Computational mandate.** Across every operator, symbol, and function in the codebase (tensor indexing/permutation, contractions, block/symmetry/fermion algebra, solvers, physics operators, and backend kernels), achieve exact baseline functional equivalence while matching or surpassing baseline execution efficiency.

## 1. Row-major memory reality and how we compute

1. **Row-major storage invariant.** Data buffers are read and interpreted in logical row-major order. Every stride calculation, axis mapping, in-place view, and external kernel interface must operate accurately on row-major memory without introducing hidden transpose copies or unnecessary allocations.
2. **Baseline semantics and optimization floor.** Baseline functions encode deliberate domain definitions and performance engineering. Before implementing any function, inspect the baseline counterpart to understand what it computes and why its execution path is fast:
   - **Exact observable semantics.** Preserve every operator's mathematical definition, physical constants/normalizations, sign/phase/triangle conventions, and full parameter effects across all active dtypes.
   - **Active optimization mindset.** Treat baseline's zero-copy views, memory-access efficiency, and kernel/algorithm choices as the minimum performance floor. Think critically about how to preserve, or further optimize, those mechanics within the new `Arena` and decoupled seams, rather than regressing to naive host loops or convenience wrappers.

## 2. Self-driven equivalence proof and daylight transparency

Verification is engineering proof of equivalence and optimization, not a gate to game:

- **Prove parity autonomously (Cross-Port).** Use `Cross-Port` tests and baseline fixtures/oracles to actively demonstrate that the optimized implementation produces the exact same results as baseline. Think for yourself what inputs (asymmetric, non-diagonal, complex, multi-stride) are required to genuinely stress row-major layout, signs, phases, and edge cases.
- **Daylight over concealment.** Surface trade-offs, unsolved edge cases, or phased `.rg` scope gaps openly in contracts and test notes. An honest documented gap is lawful progress; masking discrepancies behind weak or self-canceling tests hides defects that need daylight.
