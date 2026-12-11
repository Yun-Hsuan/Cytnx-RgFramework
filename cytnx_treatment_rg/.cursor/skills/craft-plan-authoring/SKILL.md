---
name: craft-plan-authoring
description: "Advisory (0 FATAL_ERR). Load when drafting or revising a Cursor plan or implementation harness plan, and when a todo is tagged [JIT: plan] or [JIT] Load plan. Planning also loads craft-seam-heuristics and craft-baseline-alignment. The plan artifact is English ASCII and contains an architecture landing diagram, a post-split implementation checklist, and JIT-tagged todos that name the skill each item loads. A checklist row that writes an operator or a parity test is tagged align. Do not load during an ordinary impl/ edit that is not authoring a plan. JIT alias: plan."
---

# Craft plan authoring

Modality: advisory. This skill emits 0 FATAL_ERR. It does not add a contract key or a site role.

Conversation with the human may stay in the human's language. This skill constrains the plan artifact, not the chat.

Two doors open this file:

- **Introduction.** The description above matches a turn that drafts or revises a Cursor plan. An ordinary `impl/` edit does not match it. Planning loads `plan`, `seam`, and `align` together.
- **JIT.** Alias `plan` points at `.cursor/skills/craft-plan-authoring/SKILL.md`. A step whose work is to write or revise a plan is tagged `[JIT] Load plan` or `[JIT: plan]`. The agent reads this skill before writing that plan. A pure implementation step is not tagged `plan`.

## Required plan order

Write every Cursor plan in this order.

1. **English ASCII.** Title, analysis, checklist, and todo content are English. Diagram node names are existing `@P_` ids, site stems, and file paths. Do not put non-ASCII labels on nodes.
2. **Architecture landing diagram in the analysis, before the work split.** The diagram answers where this change lands. Nodes are only the planes, sites, connectors, and files the change touches. Edges are only already lawful relations: `PORT`, `CROSS_PLANE_CONNECTOR`, `SSOT_TYPE_REF`, and the `proto/` to `impl/` and `test/` mirror. When the change lands in a single site, the diagram still shows that site's plane and the neighboring PORT this change does not touch. Use mermaid. Do not set colors or styles.
3. **Implementation checklist after the work is split into items.** Each row has an order, an action, the files, and an accept condition. When the step touches a contract, the order follows Sec. 2.1: census / `.rg`, then `.trg`, then `impl/`, then `test/`. Each row maps to one or more todos. A checklist row that writes an operator or a parity test is tagged `align`. `[JIT: none]` does not stand in for `align` on those rows.
4. **JIT todos.** Each Cursor todo `content` starts with one JIT tag. A step with no skill is `[JIT: none -- reason]`. Do not leave the tag blank.

## Closed alias table

This table lives in this skill. Do not invent an alias.

```text
plan          .cursor/skills/craft-plan-authoring/SKILL.md
shared-gate   .cursor/skills/rg-shared-gate-and-lawpack/SKILL.md
prg           .cursor/skills/rg-prg-paradigm/SKILL.md
rg            .cursor/skills/rg-rg-paradigm/SKILL.md
trg           .cursor/skills/rg-trg-paradigm/SKILL.md
seam          .cursor/skills/craft-seam-heuristics/SKILL.md
align         .cursor/skills/craft-baseline-alignment/SKILL.md
none          no skill; a reason is required
```

`plan` is this skill. Use it when the step writes or revises a Cursor plan. `seam` is the craft prior for decomposition and local control flow. `align` is the project skill for baseline semantics, row-major layout, the optimization floor, and daylight verification. `shared-gate`, `prg`, `rg`, and `trg` are the Part 3 contract skills. Seeing `plan`, `seam`, or `align` means read that skill, then act. None of these aliases emits `FATAL_ERR`.

One todo carries one JIT tag. A tag may join several aliases with ` + `.

```text
[JIT] Load plan                            # this step writes or revises a Cursor plan
[JIT: plan + seam + align] Draft the plan; apply seam axioms and baseline alignment
[JIT] Load shared-gate + prg + rg + trg    # first todo when any contract edit exists
[JIT] Load seam                            # first todo when the plan decomposes seams, binding time, or dispatch
[JIT] Load align                           # first todo when the plan touches operators, layout, or parity
[JIT: rg + prg] Census-first edit of PLANE_PRG [[sites]] and the paired .rg
[JIT: seam] Keep the vendor slot behind the seam in impl/<rel>
[JIT: align] Preserve baseline semantics and the optimization floor in impl/<rel>
[JIT: align] Prove parity with Cross-Port fixtures in test/<rel>
[JIT: none -- prose] Record a decision that needs no skill
```

Part 3 aliases do not move into `rg-03`. This table is how a later agent is told to read a skill. The constitution's On-Demand Skill Dispatch list stays the contract-edit list.

## Landing diagram shape

Replace the nodes with the real landing of that plan.

```mermaid
flowchart TD
  planeNode["@P_example"] --> siteNode["example_aggregate_action"]
  siteNode --> implFile["impl/.../example.cpp"]
  siteNode --> testFile["test/.../example_test.cpp"]
  siteNode -->|"PORT"| neighborSite["example_neighbor_read"]
```

## Checklist shape

After the split, a checklist row names the order, the action, the files, and the accept condition, and it points at a JIT todo.

```text
1. [JIT: prg + rg] Census the site row, then edit the paired .rg.
   Files: proto/<plane>/<plane>.prg, proto/<plane>/<site>/<site>.rg
   Accept: [[sites]] row matches .rg role, target_node, and cka_binding.
2. [JIT: trg] Rebuild the paired .trg after the .rg is valid.
   Files: proto/<plane>/<site>/<site>.trg
   Accept: 12-key spans and a real source digest; pair-scan orphans = 0.
3. [JIT: seam + align] Write the impl leaf behind the seam recorded in the plan.
   Files: impl/<plane>/<site>/<impl_file>
   Accept: control hub is a reified surface; no invented default branch; operator semantics match baseline.
4. [JIT: align] Mirror the site test and prove parity where the step claims it.
   Files: test/<plane>/<site>/<test_file>
   Accept: Cross-Port inputs stress the claimed behavior; gaps are named in the test notes.
```
