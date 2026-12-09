# Slice-2 Structure Reconcile Playbook v1

English ASCII. Structural knife for record_008 P1 findings. No experiment records. No AUTHORIZED.

**Audit input (immutable):** `cytnx_experiment_docs/record_008_treatment_rg_slice2_independent_audit.md`

## JIT

```text
[JIT] Load shared-gate + prg + rg + trg
Sec. 2.1: .rg -> .trg -> impl/ -> test/
```

## Locks

1. `ssot::ColdPlanResult` POD only (no shared_ptr); no `buffer_from_lease` on SSOT.
2. `adapt_forward_cold(req, ColdPlanResult*, shared_ptr<void>* keep_alive_out)`.
3. Opaque dormant `conn_planner_backend` / `conn_packaging_backend` headers.
4. Digests from `target_node` entry bytes (hpp), not sibling cpp.
5. Inline Matmul body into `matmul_owned`; candid DUMMY notes only (no new test suite).
6. Never AUTHORIZED; never edit record_001-008.
