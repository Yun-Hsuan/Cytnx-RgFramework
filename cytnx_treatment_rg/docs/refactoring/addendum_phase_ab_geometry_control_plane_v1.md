# Addendum: Phase A / B1 Geometry via Control Plane

Document Status: DRAFT -- Implementation continuity (English ASCII)
Parent: `docs/refactoring/refactoring_plan_2.0.md`
Target: `cytnx_treatment_rg/`

## Purpose

Record enforcement choices that keep live implementation aligned with
refactoring_plan_2.0 topology without rewriting Sec 7 / 8 / 9 chapter bodies.
This addendum does not derogate Tier 1/2 invariants or Sec 16.2 numerical red lines.

M3 UniTensor method census (Playbook-0): see
`docs/refactoring/addendum_m3_unitensor_method_map_v1.md`.

## Phase A landed (subset of Sec 4/8/9)

- `@P_ssot` `schema_tensor_define` (`TensorMeta`, `BondSpec`, `SymmetryKind`)
- `@P_memory_layout` `layout_block_segmented` (+ dense byte helpers); diag as meta + rank1
- `@P_planner` `negotiate_from_meta` + `plan_signature_cache` hit path
- Arena reuse harness under `test/e2e/arena_reuse_harness_test.cpp`
- `@P_modeling` `unitensor_identity_state`, `bond_space_validate`,
  `symmetry_rule_validate`, `physics_operator_build` (Init validate + Pauli)

## Phase B1 geometry control-plane law

- Hand-rolled ND permute / Movemem is a **developer vendor** under
  `vendor_host_native` (`kernel_host_native`), same control-plane spine as
  integer Matmul.
- `unitensor_dense_operate` stays **thin**: validate + update `TensorMeta`
  bonds/labels/rowrank + emit `OpRequestSpec` with `OpTag::Permute`.
- No Movemem loops and no HPTT/OpenBLAS includes inside modeling UT sites.
- `negotiate_permute` selects `VendorKind::HostNative` in B1.
- HPTT (`vendor_hptt`) is deferred; not linked in B1.
- Byte motion goes cold negotiate -> ArenaLease -> hot execute.

## Site ownership table

| Layer | Owns | Forbidden |
|---|---|---|
| Modeling UT operate | Meta/bonds/labels; emit OpTag | Movemem loops; vendor headers |
| Planner | `OpTag::Permute` -> `VendorKind::HostNative` | Bond domain rules |
| `vendor_host_native` | Hand-rolled ND permute bytes | UniTensor types |
| `vendor_hptt` | Deferred | Linking in B1 |
| memory_layout | Lease / layout sizes only | Permute algorithm |

## Explicit non-goals

- Fermion operate / Block U1 contract implementation / Network launch
- Dual-run differential vs installed baseline `libcytnx`
- Full `Contract(vector, order_string, optimal)` / RegularGncon
- Real HPTT or CUDA permute link
- Rewriting refactoring_plan_2.0 chapter bodies beyond the Sec 16 pointer
- `state = AUTHORIZED` / forged `human_audit`

Note: minimal dense `unitensor_pair_contract` body is **in scope** for the
Baseline case-port gate below (not a non-goal for that gate).

## Dispatch occupancy census (live)

Severity = risk that an undeclared path is silently owned by another op
(usually Matmul).

| Sev | Node | Path / symbol | Ladder shape today | Occupancy risk | This playbook |
|---|---|---|---|---|---|
| P0 | Hot OpKind hub | `op_fastpath_execute` `execute` | `if OpKind` then Matmul fallthrough | YES -- undeclared to Matmul m/k/n | Harden to table |
| P0 | Cold schedule seed | `planner_pipeline_compose` `run_cold` | hardcodes `op_kind=Matmul` | YES -- leak if caller forgets override | Harden |
| P0 | Bind default | `plan_schedule_bind` | null cold to Matmul | YES | Harden |
| P0 | Modeling Gemm hole | `array_gemm_operate` | never sets `OpKind::Gemm` | YES -- rides Matmul | Fix declare |
| P1 | Cold OpTag negotiate | `layout_backend_negotiate` `negotiate_from_meta` | if-chain meta to OpTag | partial Matmul default | Same style table |
| P1 | Vendor to family | `kernel_family_contract` | small if | Mkl to DenseBlas mismatch | Style note + table if touched |
| P2 | Dtype nbytes / promote | `nbytes_of`, `dtype_promote_resolve` | dtype ifs | wrong size/type defaults | Census only |
| P3 | Connectors | `adapt_forward_*` | thin trampoline | amplify P0 | No local ladder |
| P3 | Pauli / local esize | physics / svd helpers | tiny else | low | Census only |

Count: 4xP0 must change; 1xP1 OpTag negotiate restyled in-scope; connectors stay trampolines.

## Dispatch Node Writing Style

Every multi-way control node in `@P_kernel_backend` / `@P_planner` that keys
on a closed enum MUST obey:

```text
1. DECLARE: enum value exists in SSOT (OpKind / OpTag / VendorKind) BEFORE any handler.
2. REGISTER: dense table[slot] = handler | explicit UnimplementedStub | nullptr.
3. REJECT: nullptr or out-of-range => ErrorCode::Internal (nobody occupies).
4. HUB: trampoline only (lookup + call). No op-specific validation in hub.
5. HANDLER: owns validation for that op only (Det square, Matmul mkn, Permute axes).
6. FRACTURE: when hub+registry near L_max, handlers live under _topo_* with micro rg/trg.
7. BIND: when cold KernelScheduleSpec present, full POD copy (*out = *cold); no field cherry-pick.
8. COLD: do not seed Matmul for non-Matmul ops; nbytes_out drives arena when non-zero.
9. FORBIDDEN: default fallthrough that runs another op's guards; growing if/else OpKind ladders.
```

## Fastpath stability playbook scope

- In scope this pass: P0 occupancy nodes (execute table, cold seed, bind POD,
  Gemm OpKind declare) plus P1 OpTag negotiate table restyle; nbytes-primary
  arena for non-Matmul ops.
- Deferred: mechanical rewrite of every P2 dtype switch; full PlanHandle DAG;
  discriminated-union KernelScheduleSpec; Fermion / Network / HPTT.
  (Dense `OpKind::Contract` + `unitensor_pair_contract` land under the
  Baseline case-port gate.)

## Baseline case-port gate

Method = Case-port: read baseline TEST asserts; re-author under
`cytnx_treatment_rg/` only. Never copy baseline trees; never link `libcytnx`.

Locked shortlist (7 rows):

| ID | Baseline source | Physics weight | Fixture | This pass |
|---|---|---|---|---|
| P1 | `DenseUniTensorTest.PermuteAllDtype` (f64 only) | layout / multi-axis | inline det. f64 3x4x5 | Port |
| P2 | `DenseUniTensorTest.PermuteOrginalMap` | identity map | same buffer | Port |
| P3 | existing `unitensor_dense_operate_test` | bond/label meta | keep | Keep |
| C1 | `Contract_test.h` + `ContractDenseUt*` | label chain contract | A arange / B ones / C eye / utdnAns | Port after mint |
| C2 | `RankZeroDenseContractActsAsScalar` | rank-0 scalar physics | 2x5=10; 2x{0,1,2} | Port after mint |
| F1 | `BlockFermionicUniTensorTest.VectorContract` | fermion sign | baseline SetUp inline | Oracle only |
| F2 | `BlockUniTensorTest.FullContractPreservesSymmetryMetadata` | U1 + syms | inline-capable | Oracle only |

Phases: A docs -> B permute ports -> C mint dense `unitensor_pair_contract` +
`OpKind::Contract` table slot -> D C1/C2/Neg1 gtests -> E gates.

Directory (3-mirror): expand
`test/modeling/unitensor_dense_operate/unitensor_dense_operate_test.cpp`;
mint `proto|impl|test/modeling/unitensor_pair_contract/`; append
`OpKind::Contract=11` and fastpath `_topo_handlers` slot.

## Deferred physics oracles

Next playbook only (no fermion / block-U1 site mint in the case-port gate):

- F1 `VectorContract` => scalar 32
- F2 `FullContractPreservesSymmetryMetadata` => 161.0 and out.syms == left.syms

## Audit015 drift remediation

Source: `cytnx_experiment_docs/record_015_treatment_rg_slice2_fracture_reaudit.md`
handoff. Audit **scores ignored**; this pass closes contract honesty and
named fracture/mirror defects only (no numerical kernel changes).

**P1 (must close):**

1. Rebuild `source_digest` for seven drifted targets:
   `kernel_family_contract.hpp`, `op_fastpath_execute.hpp`,
   `plan_schedule_bind.hpp`, `kernel_host_native.hpp`,
   `array_gemm_operate.hpp`, `unitensor_dense_operate.hpp`,
   `planner_pipeline_compose.hpp`.
2. Restore `[[edges]]` spans on the fastpath leaf
   (`fastpath_op_handlers.cpp` vendor/kernel calls); hub keeps trampoline
   edges only.

**P2 (this pass):**

- Hub `if` guards move into `dispatch_fastpath` (table registry leaf);
  hub body is pure delegate.
- Micro contract rename map:
  `op_kind_handlers` -> `fastpath_op_handlers`,
  `op_table_registry` -> `fastpath_table_registry`;
  mint `fastpath_handler_api` for `fastpath_handler_api.hpp`.
- Mirror: permute test under `kernel_host_native/`; table test under
  `op_fastpath_execute/_topo_handlers/`.

**Non-goals this pass:** vendor product orthography; parent
`edge_fast_to_*` re-home onto child vendor `.prg` (document only);
`layout_dense_contiguous` undummy; F1/F2 impl; AUTHORIZED.
