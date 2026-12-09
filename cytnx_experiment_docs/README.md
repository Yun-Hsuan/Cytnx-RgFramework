# Experiment records

This directory is reserved for comparison experiment records between `cytnx_baseline_snapshot`, `cytnx_control_plain` and `cytnx_treatment_rg`: run results, measurements and review notes.

- Plans, specifications and rule drafts do not belong here. Treatment documents live in `cytnx_treatment_rg/docs/`.
- Each record file carries a consecutive number in its name, for example `record_001_<topic>.md`, so the order of runs is always clear.
- Earlier plan and note material that used to live here is kept in git history, in commits `04d5a835` and `d33c3ad2`.

## Index

- [`record_001_treatment_rg_slice2_strangler_metric_audit.md`](record_001_treatment_rg_slice2_strangler_metric_audit.md) — Slice-2/2b strangler directory audit, coupling evidence (modeling→memory include leak), and six experiment metric scores (gtest 8/8 under Pixi).
- [`record_002_treatment_rg_slice2_audit_remediation_handoff.md`](record_002_treatment_rg_slice2_audit_remediation_handoff.md) — Handoff after record_001: P0/P1/P2 classification pointer to treatment `slice2_audit_remediation_v1.md` (no rewrite of record_001; code knife not run).
- [`record_003_treatment_rg_slice2_strangler_metric_audit_current.md`](record_003_treatment_rg_slice2_strangler_metric_audit_current.md) — Current-version re-audit (same standard as record_001): trees, coupling leak still open, six metrics with deltas vs record_001; process docs improved, P0 code knife not run.
- [`record_004_treatment_rg_slice2_codepass_rescore.md`](record_004_treatment_rg_slice2_codepass_rescore.md) — Post CODE-PASS re-score: modeling→memory leak closed, O1-O7 landed, six metrics vs record_003; records 001-003 untouched.
- [`record_005_treatment_rg_slice2_postfix_metric_audit.md`](record_005_treatment_rg_slice2_postfix_metric_audit.md) — Post-CODE-PASS full audit (record_001 standard): P0 memory leak CLOSED; residual transitive Domain AST via sibling connectors; six metrics vs r001/r004.
- [`record_006_treatment_rg_slice2_endpoint_consumer_fix.md`](record_006_treatment_rg_slice2_endpoint_consumer_fix.md) — Endpoint-consumer fix: modeling no longer consumes conn_planner_memory/conn_memory_backend; cold path owned by @P_planner; gtest 8/8; residual R1 opaque siblings remain.
- [`record_007_treatment_rg_slice2_opaque_sibling_connectors.md`](record_007_treatment_rg_slice2_opaque_sibling_connectors.md) — R1 CLOSED: opaque conn_modeling_planner/backend headers; ssot::ColdPlanResult; O2 bans modeling Domain includes; gtest 8/8.
- [`record_008_treatment_rg_slice2_independent_audit.md`](record_008_treatment_rg_slice2_independent_audit.md) — Independent re-audit of the working tree (record_001 format). Hot-path memory leak stays closed; no AUTHORIZED stamp; residual dormant connector header, stale digests, and SSOT census gaps. Six metrics below the record_007 self-scores.
- [`record_009_treatment_rg_slice2_independent_reaudit.md`](record_009_treatment_rg_slice2_independent_reaudit.md) — Independent re-audit after the record_008 repair. Digests 54/54, connector headers opaque, SSOT ColdPlanResult is POD, O2b guards connector headers, gtest 8/8. Residual: unspanned op_fastpath calls and memory_host PORT gap.
- [`record_010_treatment_rg_slice2_expansion_reaudit.md`](record_010_treatment_rg_slice2_expansion_reaudit.md) — Independent re-audit of vendor subplanes plus Gemm/Det/pair/SV. Same @P_kernel_backend; modeling stays on endpoint connectors; Pixi gtest 15/15. Residuals: empty fastpath spans, three stale digests, memory_host PORT gap.
- [`record_011_treatment_rg_slice2_linalg_reaudit.md`](record_011_treatment_rg_slice2_linalg_reaudit.md) — Independent re-audit of InvM/Lstsq/Eig/Eigh/SVD/Gesvd/QR. Digests 68/68; Pixi gtest 32/32; vendor SDK isolation at configure. Residuals: stale fastpath and compose spans.
