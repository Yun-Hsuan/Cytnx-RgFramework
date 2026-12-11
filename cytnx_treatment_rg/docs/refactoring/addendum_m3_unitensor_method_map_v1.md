# Addendum: M3 UniTensor Method Map (Playbook-0 Census)

Document Status: DRAFT -- Implementation continuity (English ASCII)
Parent: `docs/refactoring/refactoring_plan_2.0.md`
Companion: `docs/refactoring/addendum_phase_ab_geometry_control_plane_v1.md`
Target: `cytnx_treatment_rg/`

## Purpose

SSOT census mapping baseline UniTensor behavioral methods to M3 modeling
sites. Boundary **A** only (nine M3 DOMAIN_CORE sites). Implementation lands
in separate Thick JIT child playbooks after this census Exit (`M3_CENSUS_OK`).

## Presentation facade vs M3

- **Presentation facade** (`@P_presentation`: `facade_tensor_expose`,
  `binding_unitensor_export`, public `cytnx::UniTensor` class / pybind) is
  **deferred** (Slice 5). It is a thin wrapper that will call into M3.
- **M3 owns behavior.** Under boundary A, every baseline behavioral method
  must appear in the method map below with an M3 site owner, and eventually
  a callable modeling API + test. Spelling may be
  `unitensor_dense_operate::permute_owned` rather than `ut.permute(...)`
  until presentation lands.
- Claiming `UniTensor.hpp` class parity without M3 APIs is forbidden.

## UniTensor method map (baseline -> M3 site)

Columns: `baseline_symbol | backend | m3_site | status | playbook_id | case_port_id`

Status seeds: `landed` / `partial` / `todo` / `DEFER_*`.

### Init / identity / meta validate

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| Init / kind select (Dense/Block/Fermion) | All | unitensor_identity_state | partial | P1_Dense / P3_Block / P4_Fermion | NONE |
| from_Bonds / bond dim checks | All | bond_space_validate | partial | P1_Dense | NONE |
| Symmetry mix / fermion kind rules | All | symmetry_rule_validate | partial | P3_Block / P4_Fermion | NONE |
| from_Tensor / Init_by_Tensor | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| from_Bonds + qnums Init | Block | unitensor_block_operate | landed | P3_Block | NONE |
| Fermionic Init + sign table | Fermion | unitensor_fermion_operate | landed | P4_Fermion | NONE |

### Labels / bonds / rowrank / braket

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| labels / relabel / relabels | All | unitensor_dense_operate (Dense); block/fermion sites | landed | P1_Dense | NONE |
| bonds / set_rowrank / braket_form | All | unitensor_identity_state + operate sites | partial | P1_Dense | NONE |
| shape / flattened_dimension | All | unitensor_dense_operate | landed | P1_Dense | NONE |

### Permute / relabel geometry

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| permute / permute_ | Dense | unitensor_dense_operate | landed | P1_Dense | P1 / P2 |
| permute rowrank argument | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| permute / relabel | Block | unitensor_block_operate | landed | P3_Block | B1 |
| permute with fermion signs | Fermion | unitensor_fermion_operate | todo | P4_Fermion | NONE |
| permute_nosignflip | Fermion | unitensor_fermion_operate | todo | P4_Fermion | NONE |

### combineBond(s) / reshape

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| combineBond / combineBonds | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| reshape | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| combineBonds / group_basis_ | Block | unitensor_block_operate | partial | P3_Block | B2 |

### Trace / Transpose / Conj / Dagger

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| Trace | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| Transpose | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| Conj / Dagger | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| Trace / Transpose / Dagger | Block | unitensor_block_operate | partial | P3_Block | B3 |
| Trace / Transpose / Dagger | Fermion | unitensor_fermion_operate | todo | P4_Fermion | NONE |

### contract / Contract pairwise

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| contract / Contract pairwise | Dense | unitensor_pair_contract | landed | P2_Contract | C1 / C2 |
| Contract chain left-assoc / multi-label | Dense | unitensor_pair_contract | landed | P2_Contract | C1 |
| contract | Block | unitensor_pair_contract + unitensor_block_operate | landed | P3_Block | F2 |
| contract + fermion signs | Fermion | unitensor_pair_contract + unitensor_fermion_operate | landed | P4_Fermion | F1 |
| Contract(vector, order_string, optimal) | All | DEFER (M4 / ncon) | DEFER_m4 | DEFER | NONE |

### to_dense / is_diag / diag convert

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| is_diag meta | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| to_dense / diag convert | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| Diagonal block preserve | Block | unitensor_block_operate | landed | P3_Block | NONE |

### get / put block

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| get_block / put_block / get_blocks | Block | unitensor_block_operate | landed | P3_Block | NONE |
| get_block / put_block (fermionic) | Fermion | unitensor_fermion_operate | partial | P4_Fermion | G1 / P1 |
| at / elem_exists sparse | Block | unitensor_block_operate | landed | P3_Block | B4 |

### Elementwise Add / Sub / Mul / Div

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| Add_ / Sub_ / Mul_ / Div_ (Dense) | Dense | unitensor_dense_operate | landed | P1_Dense | NONE |
| Elementwise (Block) | Block | unitensor_block_operate | todo | P3_Block | NONE |
| Elementwise (Fermion) | Fermion | unitensor_fermion_operate | todo | P4_Fermion | NONE |

### truncate / group_basis (Band1 keep-chi vs Band3 compose)

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| truncate (bonds / sectors) | Block | unitensor_block_operate | landed | P3_Block | B5 |
| group_basis_ | Block | unitensor_block_operate | landed | P3_Block | B2 |
| truncate (Dense stub) | Dense | unitensor_dense_operate | partial | P1_Dense | NONE |
| sv keep-chi / tol pack (Band1) | Dense | array_sv_truncate | landed | Struct_Cap | T1 |
| random / ones fill (Band1) | Dense | array_fill_operate | landed | P9_Itebd | F1 / F2 |

### Fermion signflip / twist

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| _signflip / swapsigns / lhssigns | Fermion | unitensor_fermion_operate | landed | P4_Fermion | F1 |
| twist_ / fermion_twists_ / apply | Fermion | unitensor_fermion_operate | partial | P4_Fermion | S2 |

### Physics gates / spin

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| pauli_x / pauli_y / pauli_z | All | physics_operator_build | landed | P6_Physics | PX / PY / PZ |
| hadamard / swap / toffoli / cntl_gate_2q | All | physics_operator_build | partial | P6_Physics | H / W1 / TF1 / CG1 |
| Sz / Sp / Sn_shalf (+ QN bonds) | All | physics_operator_build | partial | P6_Physics | SZ / SP / SN / QZ / QP / QSN |

### UT-facing decompositions / Krylov (Band2 vs Band3)

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| Svd / Gesvd on UT | Dense/Block | unitensor_block_decompose (wrap Band2) | landed | P5_Decompose | D1 / D2 |
| Eigh / Eig on UT | Dense/Block | unitensor_block_decompose (wrap Band2) | landed | P5_Decompose | D3 |
| Svd_truncate compose (Band3) | Dense | unitensor_block_decompose trampoline -> svd + array_sv_truncate | landed | Struct_Cap | ST1 |
| normalize_ / diag inv (Band2) | Dense | array_diag_operate | landed | Struct_Cap | N1 / N2 |
| ExpH / Kron (Band2) | Dense | array_exph_operate / array_kron_operate | landed | P9_Itebd | K1 / E1 |
| Lanczos / Arnoldi / Krylov (Band3) | All | unitensor_krylov_solve | partial | P8_Krylov | K1 / K1b / E1 / E2 / E3 / AX1 |
| array_* SVD/Eigh (unlabeled Band2) | n/a | array_* sites (reuse) | landed | P5_Decompose | NONE |

### Deferred outside modeling M3 (still inventoried)

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| Save / Load (.cytnx) | All | @P_persistence (not M3) | DEFER_persistence | DEFER | NONE |
| to_ / Device migrate | All | device paths | DEFER_gpu | DEFER | NONE |
| Network / ncon / Gncon | All | M4 sites (Band3 peer of Krylov/Contract) | DEFER_m4 | DEFER | NONE |
| Public UniTensor class / pybind | All | @P_presentation | DEFER_presentation | DEFER | NONE |

## P1 Dense pack API lock

Playbook-1 (`M3 Dense Operate Pack`) owns `unitensor_dense_operate` f64 APIs:

- Meta: `flattened_dimension`, `from_buffer`, `relabel_owned`, `set_rowrank_owned`
- Geometry: `permute_owned` (+ optional rowrank), `reshape_owned`, `combine_bonds_owned`
- Algebra: `transpose_owned`, `dagger_owned` (== transpose f64), `conj_owned` (copy f64),
  `trace_owned`
- Elementwise / diag: `mul_scalar_owned`, `add_same_owned`, `to_dense_from_diag_owned`
- Dense `truncate`: **partial** stub returning Invalid; full semantics deferred P3/P5

Shared result type: `DenseOwnedResult` (meta + view + keep_alive). No Block/Contract/presentation.

## Child Thick JIT playbook index

| Order | Playbook name | Owns | Exit slogan |
|---|---|---|---|
| 0 | M3 UniTensor Roadmap Playbook-0 Census (this doc) | method map SSOT | M3_CENSUS_OK |
| 1 | M3 Dense Operate Pack | thicken unitensor_dense_operate (+ identity gaps) | M3_DENSE_OK |
| 2 | M3 Contract Thicken | thicken unitensor_pair_contract; never empty | M3_CONTRACT_OK |
| 3 | M3 Block Operate Pack | mint unitensor_block_operate + F2=161 | M3_BLOCK_OK |
| 4 | M3 Fermion Operate Pack | mint unitensor_fermion_operate + F1=32 | M3_FERMION_OK |
| 5 | M3 Decompose Pack | mint unitensor_block_decompose wrap array SVD/Eigh | M3_DECOMPOSE_OK |
| 6 | M3 Physics Pack | thicken physics_operator_build UT factories | M3_PHYSICS_OK |
| 7 | M3 Integration Gates | Shared + map statuses closed | M3_UNITENSOR_CAPABILITY_OK |
| 8 | Structural Capability (three-band) | taxonomy + first census slice + mem law | M3_STRUCT_CAPABILITY_CENSUS_OK / M3_MEM_OWNERSHIP_OK |
| 9 | M3 Krylov Pack | linop_matvec_apply + unitensor_krylov_solve (Gnd f64) | M3_KRYLOV_OK |
| 10 | M3 Dense iTEBD Cap | fill/Kron/ExpH mounts + dense/pair/physics missing symbols | M3_ITEBD_DENSE_OK |
| 11 | M3 Block Geom Pack | unitensor_block_operate diag-shell permute/group_basis/Trace/elem/truncate | P11_BLOCK_DIAG_OK |
| 12 | M3 Fermion Geom Pack | unitensor_fermion_operate per-block signflip / fermion_twists_ / scalar get/put | P12_FERMION_GEOM_OK |
| 13 | M3 Physics Geom Pack | physics_operator_build swap / toffoli / cntl and QN Sz/Sp/Sn | P13_PHYSICS_GEOM_OK |
| 14 | M3 Krylov Exp Pack | unitensor_krylov_solve lanczos_exp_f64 and arnoldi_exchange_f64 | P14_KRYLOV_GEOM_OK |

Rule: do not open playbook N+1 until N Exit slogan is printed. Each child is its
own Thick JIT (checklists, digests, Shared subset, drift alarms).

## P8 Krylov pack API lock

Playbook-9 (`M3 Krylov Pack`) owns Band3 Krylov first cut under `@P_modeling`.
**Not** `unitensor_block_decompose` body. Compass = baseline `LinOp` + `Lanczos_Gnd_Ut`.

### Chosen APIs (do not reinterpret)

Site A — `linop_matvec_apply` (DOMAIN_CORE), CKA `linop.matvec.apply`:

```cpp
struct LinOpMatvecResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView y;
  std::shared_ptr<void> keep_alive;
};

// Default path: gemm_owned / matmul_owned with B cols == 1.
LinOpMatvecResult matvec_dense_f64(
    const ssot::LayoutDesc& a_layout, const void* a, std::uint64_t a_nbytes,
    const void* x, std::uint64_t x_nbytes);
```

Site B — `unitensor_krylov_solve` (DOMAIN_CORE), CKA `unitensor.krylov.solve`:

```cpp
using MatvecFn = LinOpMatvecResult (*)(const void* ctx, const void* x, std::uint64_t x_nbytes);

struct KrylovHop {
  std::uint64_t nx;
  ssot::Dtype dtype;  // Float64 first cut
  MatvecFn matvec;
  const void* ctx;
};

struct LanczosGndResult {
  ssot::ErrorCode code;
  double E0;
  ssot::DenseBufferView psi;
  std::shared_ptr<void> keep_alive;
};

LanczosGndResult lanczos_gnd_f64(const KrylovHop& hop, const double* tin,
                                 std::uint64_t tin_nbytes, double cvg_crit,
                                 std::uint64_t maxiter, bool is_v);
```

### Cross-Ports

| ID | Assert (baseline-aligned) |
|---|---|
| **K2** | with `linop_matvec_apply`: 2x2 `{2,0;0,3}` @ `{1,0}` → `{2,0}`; `@ {0,1}` → `{0,3}` |
| **K1** | with `lanczos_gnd_f64`: same Hermitian diag → `E0 ~= 2` within ~1e-8 (or CvgCrit); if `is_V`, `|ψ|` ~1 and Rayleigh ~ E0 |
| **K1b** | Tin already eigenvector of smaller eig → early/trivial converge to E0~2 |

### DEFER (out of this pack)

Arnoldi; `Lanczos_Exp`; `Lanczos_ER`; ARPACK `which=`; Block/Fermion Hop; Complex128 Krylov; UniTensor class facade; `@P_presentation`; Network; stuffing into `unitensor_block_decompose`.

Exit slogan: `M3_KRYLOV_OK`.

## Audit017 drift remediation

Source: `cytnx_experiment_docs/record_017_treatment_rg_slice2_krylov_reaudit.md` Sec. 5.
Contract honesty only. No numerical kernel change. Krylov Hop stays function-pointer
(`hop.matvec`). Never AUTHORIZED / forged `human_audit`.

| ID | In scope |
|---|---|
| P1-1 | Span `hop.matvec` at cpp 188/219 on `edge_krylov_to_linop` in `unitensor_krylov_solve.trg` |
| P1-2 | Rebuild `build_graph_compose.trg` digest to match `CMakeLists.txt` (`e669e02b…`) |
| P2-1 | Retarget six SVD/Gesvd `caller_line` onto the call (54/86/96/101 and 53/85) |

DEFER (handoff unchanged): parent/child `edge_fast_to_*` PORT split; vendor product-name
orthography; DUMMY-only sites; MKL/cuBLAS unlink; permute oracle vs `permute_nd_f64`.

Exit slogan: `AUDIT017_DRIFT_OK`.

## P9 Dense iTEBD capability API lock

Playbook-10 (`M3 Dense iTEBD Cap`) owns Band1 fill / Band2 Kron·ExpH / Band3
clone·item·put_block·diag Contract mounts under `@P_modeling`.

**Not** `@P_presentation`. **Not** U1/tag iTEBD. **Not** an iTEBD application.
Compass for which wheels: baseline `example/iTEBD/iTEBD.py` only.
Docs CyTensor sample is not a Chosen source.

### Census table (baseline -> M3)

| # | Baseline call | M3 owner | Live at lock |
|---|---|---|---|
| 1 | `physics.pauli(z/x).real()` | `physics_operator_build` | Complex128 landed; Dtype-aware real path needed |
| 2 | `eye(2)` | `array_fill_operate` | missing site |
| 3 | `linalg.Kron` | `array_kron_operate` | missing |
| 4 | scalar `*` / `+` | `unitensor_dense_operate` mul_scalar/add_same | landed |
| 5 | `linalg.ExpH(H,-dt)` | `array_exph_operate` | missing |
| 6 | `reshape_(2,2,2,2)` | `reshape_owned` | landed |
| 7 | `UniTensor(Tensor)` | `from_buffer` | landed |
| 8 | `UniTensor([Bond...],labels=)` | `init_identity` + `relabel` | landed |
| 9 | `set_rowrank_` | `set_rowrank_owned` | landed |
| 10 | `random.normal_(get_block_())` | fill `normal` | missing |
| 11 | `is_diag=True` la/lb | `init_identity(..., is_diag=true)` | meta OK |
| 12 | `ones(chi)` + `put_block` | fill `ones` + dense put | missing |
| 13 | `relabel_` / `relabel(old,new)` | `relabel_owned` | landed |
| 14 | `Contract` (incl. diag×dense) | `unitensor_pair_contract` | dense OK; diag path missing |
| 15 | `clone` | dense clone/copy | gap |
| 16 | `.item()` | rank-0 extract | gap |
| 17 | `permute_` / `set_rowrank_` | landed | landed |
| 18 | `linalg.Svd_truncate` | `svd_truncate_owned_ut` | landed ST1 |
| 19 | `la.normalize_()` | `normalize_diag` wrap | array landed; UT wrap gap |
| 20 | `1./lb` | `diag_inv` wrap | array landed; UT wrap gap |

### Chosen APIs (do not reinterpret)

```cpp
// array_fill_operate CKA array.fill.operate
ssot::ErrorCode eye(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode ones(ssot::Dtype dtype, void* out, std::uint64_t n);
ssot::ErrorCode normal(ssot::Dtype dtype, void* out, std::uint64_t n,
                       double mean, double stddev, std::uint64_t seed);

// array_kron_operate CKA array.kron.operate
struct KronOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};
KronOwnedResult kron_owned(const ssot::OpRequestSpec& req);

// array_exph_operate CKA array.exph.operate
struct ExpHOwnedResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};
ExpHOwnedResult exph_owned(const ssot::OpRequestSpec& req, double a);

PauliFixture build_pauli(PauliGate gate, ssot::Dtype dtype = ssot::Dtype::Complex128);

DenseOwnedResult clone_owned(const ssot::TensorMeta& in, const void* data,
                             std::uint64_t nbytes);
double item_scalar(const ssot::TensorMeta& meta, const void* data,
                   std::uint64_t nbytes, ssot::ErrorCode* code);
DenseOwnedResult put_block_owned(const ssot::TensorMeta& in, const void* data,
                                 std::uint64_t nbytes, const void* block,
                                 std::uint64_t block_nbytes);
DenseOwnedResult normalize_diag_owned(const ssot::TensorMeta& in, const void* data,
                                      std::uint64_t nbytes);
DenseOwnedResult diag_inv_owned(const ssot::TensorMeta& in, const void* data,
                                std::uint64_t nbytes, double eps);
```

### Cross-Ports

| ID | Assert |
|---|---|
| **F1** | `eye(Float64, 2)` → `[[1,0],[0,1]]` |
| **F2** | `ones(Float64, 3)` all 1; `normal` same seed twice equal; values finite |
| **K1** | Kron `I2 ⊗ Sz` equals handwritten 4x4 |
| **E1** | ExpH(diag(1,2), a=-0.1) ≈ diag(e^{-0.1}, e^{-0.2}) within 1e-10 |
| **P1** | `build_pauli(Z)` default Complex128; `build_pauli(Z, Float64)` diag(1,-1) |
| **D1** | is_diag ones; diag-inv wrap; Contract(lb_inv, A) shape OK |
| **D2** | rank-0 Contract `item` = handwritten scalar |
| **N1w** | UT wrap of `normalize_diag` on ones length-2 |
| **L1** | clone deep-copy independent; put_block ones into is_diag |
| **IG-ITEBD** | Pauli→Kron→mul/add→ExpH→reshape meta→pair Contract→Svd_truncate still green |

Dtype doctrine A/B/C. First-cut implements Float64 path; other dtypes return
`ErrorCode::Dtype`. Phrase as "path not widened", never "missing dtype management".

DEFER: `@P_presentation`; U1/tag; Network/M4; Arnoldi/Exp Krylov; Block/Fermion geom;
pybind; AUTHORIZED.

Exit slogan: `M3_ITEBD_DENSE_OK`.

## Structural capability census (Phase 1) — three-band taxonomy

Compass = dense TFIM iTEBD APIs; deliverable = mounts not example/.
Presentation / pybind **out of scope**.

| Band | Owns | Must NOT own |
|---|---|---|
| 1 Direct buffer | permute/transpose/reshape, truncate keep-chi/pack, random/ones fill | Vendor SVD; Krylov |
| 2 Linalg | svd/eigh/gemm/ExpH/Kron, normalize_/diag inv (vendor via controller) | Bond-policy truncate; Network |
| 3 UniTensor algorithms | Contract, Network (M4), Krylov/LinOp, Svd_truncate **compose** | Raw LAPACK; nbytes tables |

Mount table (Chosen):

| Capability | Band | Mount |
|---|---|---|
| permute/transpose/reshape | 1 | unitensor_dense_operate |
| truncate keep-chi | 1 | array_sv_truncate |
| random/ones | 1 | array_fill_operate (landed) |
| svd/eigh | 2 | array_svd_operate / array_eigh_operate |
| ExpH/Kron | 2 | array_exph_operate / array_kron_operate (landed) |
| normalize_/diag inv | 2 | array_diag_operate |
| Contract | 3 | unitensor_pair_contract |
| Svd_truncate | 3 compose | unitensor_block_decompose trampoline -> Band2 svd + Band1 truncate |
| Krylov | 3 | unitensor_krylov_solve (Gnd f64 partial; Arnoldi/Exp DEFER) |
| Network | 3 | M4 DEFER |
| Pauli | special | physics_operator_build |

Krylov is **not** unitensor_block_decompose body. Network peers Krylov/Contract at Band3.

## Deferred outside A

- M4: Network, ncon, Gncon, RegularGncon, contraction_tree
- `@P_presentation` facade and pybind
- GPU / CUDA device paths
- `@P_persistence` `.cytnx` Save/Load implementation
- Dual-run vs installed baseline `libcytnx`
- `state = AUTHORIZED` / forged `human_audit`

## Anti-drift

- Empty `unitensor_pair_contract` after P2 is FATAL
- Implementing a method not on this map without adding a row is STOP
- Coding Dense/Block/Fermion under Playbook-0 is STOP
- Deferred defects (e.g. DEF-001 matmul/ctest teardown): see
  `docs/refactoring/known_deferred_defects_v1.md`

## P2 Contract pack API lock

Playbook-2 (`M3 Contract Thicken`) owns `unitensor_pair_contract` f64 APIs:

- Pair: `contract_pair_owned` (label match -> gather -> `OpKind::Contract`)
- Chain: `contract_chain_owned` — left-fold `(((T0*T1)*T2)*...)`; `n_tensors < 2`
  => Invalid; no ncon/optimal order (M4 deferred)
- Multi-label: pair path contracts all common labels; chain inherits
- Block/Fermion contract rows stay outside this pack (P3/P4)

Result type: `ContractOwnedResult`. Never empty site after this pack.

## P3 Block pack API lock

Playbook-3 (`M3 Block Operate Pack`) mints `unitensor_block_operate` for **diag U1
shell + F2 only** (f64). Baseline F2 uses ComplexDouble with imag=0; DRAFT uses
Float64 real oracle.

Chosen APIs:

- `init_diag_u1_owned`, `put_sector_fill_owned`, `get_sector_view`
- `contract_diag_full_owned` — F2 narrow full-leg diag contract (LOCAL_EPHEMERAL);
  does **not** widen `unitensor_pair_contract`

F2=161 fixture:

```text
n_sectors=5 degs={3,2,1,1,5} fill[i]=i+1
labels left {a,b} right {b,a}
oracle = sum fill[i]^2 * deg[i] = 161.0
```

Defer this pack: general non-diag Block contract, permute/combine/Trace/elementwise/
truncate/group_basis/at, Fermion/F1, SSOT qnum schema expansion, memory_layout AST.

## P4 Fermion pack API lock

Playbook-4 (`M3 Fermion Operate Pack`) mints `unitensor_fermion_operate` for
**FermionParity vector shell + F1 only** (f64). Does **not** widen
`unitensor_pair_contract`.

Chosen APIs:

- `init_fparity_rank3_owned`, `transpose_dual_owned`
- `contract_vector_f1_owned` — F1 narrow contract with fixture sign table
  (LOCAL_EPHEMERAL)
- `signflip_of` — F1 result stub only (full swapsigns/lhssigns DEFER)

F1=32 fixture:

```text
8 nnz values 1..8; S = {+1,+1,-1,-1,-1,-1,+1,+1}
oracle = sum S[i]*v[i]*v[i] = 32.0
signflip stub = false
```

Cross-Port (same gtest as oracle): n_bonds==0, rowrank==0, sym_kind FermionParity,
signflip false, scalar 32.0. DEFER: EXPECT_THROW non-scalar item.

Defer: general Fermion permute/Trace/Elementwise/twists/get_put, full swapsigns,
pair_contract widen, memory_layout AST.

## P5 Decompose pack API lock

Playbook-5 (`M3 Decompose Pack`) mints `unitensor_block_decompose` as **Dense f64
thin wrap** over landed `array_svd_operate` / `array_eigh_operate` (SAME_PLANE_PORT).
Census stem stays `unitensor.block.decompose`; first-cut is not Block physics.

Chosen APIs:

- `svd_owned_ut` -> `modeling::svd_owned`
- `eigh_owned_ut` -> `modeling::eigh_owned`

Cross-Port (same pack):

- D1: 2x2 diag `{2,0,0,1}` -> S ~= `{2,1}`
- D2: 1x1 DenseOneElem -> `S[0]==abs(a)`
- D3: 2x2 Hermitian `{2,0,0,3}` -> w ~= `{2,3}`

Defer: Gesvd UT (D4), Eig, Lanczos/Arnoldi, Block/Fermion sector decompose, UT truncate.

## P6 Physics pack API lock

Playbook-6 (`M3 Physics Pack`) thickens `physics_operator_build` UT factories (POD
fixtures + identity PORT). No presentation UniTensor. No Generator plane.

Chosen APIs:

- `build_pauli` (X/Y/Z) — existing
- `build_hadamard` — unnormalized `[[1,1],[1,-1]]` Complex128
- `build_sz_shalf` / `build_sp_shalf` / `build_sn_shalf` — no-QN only

Cross-Port ids (same pack): **PX PY PZ H SZ SP SN**

Defer: swap / toffoli / cntl_gate_2q; Sz/Sp/Sn **+ QN bonds**; `physics::spin(S)` full.

## P7 Integration pack API lock

Playbook-7 (`M3 Integration Gates`) owns **gates + map audit**, not new UT
factories and not a new modeling site. Closed = audited statuses
(`landed` | intentional `partial` | intentional `todo`), **not** all-landed.

Chosen Cross-Port gates (same pack as e2e harness):

- **IG1**: `build_pauli(X)` -> Ok / Complex128 / 2 bonds
- **IG2**: f64 dense -> `contract_pair_owned` (C1-shaped left step)
- **IG3**: f64 2x2 diag `{2,0,0,1}` -> `svd_owned_ut` S ~= `{2,1}` (D1)

Harness: `test/e2e/unitensor_integration_gates_test.cpp` (no DOMAIN_CORE mint).

Shared smoke: physics + identity + dense/block/fermion/decompose/pair +
fastpath + integration gates. DEF-001 (`array_matrix_multiply_test` teardown)
is noise, not Exit fail.

### P7 closed inventory (intentional DEFER)

- Block geom: permute/combine/Trace/elem/at/truncate/group_basis (`todo`)
- Fermion geom: permute/signflip full/Trace/elem/get_put/twists (`todo`)
- Dense truncate stub (`partial`); Init/bond/symmetry/braket gaps (`partial`)
- Physics: swap/toffoli/cntl; Sz/Sp/Sn + QN (`partial` defer)
- Decompose: Gesvd UT (`todo` / pack defer); Krylov mount moved to unitensor_krylov_solve
- Outside A: M4 Network/ncon; presentation/pybind; GPU; dual-run; AUTHORIZED

| baseline_symbol | backend | m3_site | status | playbook_id | case_port_id |
|---|---|---|---|---|---|
| integration_gates_e2e | All | test/e2e | landed | P7_Integration | IG1 / IG2 / IG3 |

## P11 Block geom API lock

Playbook-11 (`M3 Block Geom Pack`) gap-fills the existing `unitensor_block_operate` site. Carrier is `BlockOwnedResult`; combineBonds returns Invalid; elementwise Add/Sub stays todo. Not `@P_presentation`. Not a new class.

```cpp
BlockOwnedResult permute_diag_owned(const BlockOwnedResult& in,
                                   const std::uint64_t* axes,
                                   std::uint64_t n_axes);
BlockOwnedResult group_basis_diag_owned(const BlockOwnedResult& in);
BlockOwnedResult combine_bonds_diag_owned(const BlockOwnedResult& in,
                                         const std::uint64_t* axes,
                                         std::uint64_t n_axes);
BlockOwnedResult trace_diag_owned(const BlockOwnedResult& in);
struct ElemExistsResult {
  ssot::ErrorCode code;
  bool exists;
};
ElemExistsResult elem_exists_diag(const BlockOwnedResult& in,
                                  std::uint64_t row,
                                  std::uint64_t col);
BlockOwnedResult truncate_diag_owned(const BlockOwnedResult& in,
                                    std::uint64_t keep_dim);
```

Pack Exit flips Block permute to landed (B1), combineBonds to partial (B2), group_basis_ to landed (B2), Trace to partial (B3), elem_exists to landed (B4), and truncate to landed (B5). Elementwise Add/Sub stays todo. Transpose and Dagger stay unwritten.

## P12 Fermion geom API lock

Playbook-12 (`M3 Fermion Geom Pack`) gap-fills `unitensor_fermion_operate`. Sign rules stay on this site. Not the Block checklist. Not `@P_presentation`.

Two-block fixture: qnums `{0,0}` value `2`, and `{1,0}` value `3`. `rowrank` is 0. Both bonds are Ket. Odd qnum toggles `signflip`. A second `fermion_twists_` restores both bits.

```cpp
struct FermionBlock {
  std::int64_t qnum[4];
  double value;
  bool signflip;
};
FermionOwnedResult init_fparity_blocks_owned();
bool signflip_block(const FermionOwnedResult& in, std::uint64_t idx,
                    ssot::ErrorCode* code);
FermionOwnedResult fermion_twists_owned(const FermionOwnedResult& in);
struct BlockValueResult {
  ssot::ErrorCode code;
  double value;
};
BlockValueResult get_block_fparity(const FermionOwnedResult& in,
                                   std::uint64_t idx);
FermionOwnedResult put_block_fparity(const FermionOwnedResult& in,
                                     std::uint64_t idx, double value);
```

Pack Exit marks twist `partial` (S2; apply unwritten) and fermionic get/put `partial` (G1 / P1; qidx overload unwritten). `_signflip / swapsigns / lhssigns` stays `landed` for the F1 stub. `signflip_of` stays the F1 scalar reader. F1 oracle stays `32`.

## P13 Physics geom API lock

Playbook-13 (`M3 Physics Geom Pack`) gap-fills `physics_operator_build` on `@P_modeling`. Factories stay in the flat namespace `cytnx::modeling`. Not `@P_presentation`. Not a user class. `cytnx::physics` and pybind stay deferred.

swap/toffoli/cntl numbers come from Physics.cpp assignments; QN 0.5 comes from PhysicsSpin.HalfComponents; no baseline gtest calls these qgate functions.

`PauliFixture::buf[8]` stays the 2x2 carrier. Swap, toffoli, and cntl use `WideGate`. QN charges live on `QnSpinFixture`. `BondSpec` has no qnum array. QN factories call `validate_bond_space` and `scan_symmetry` through `edge_physics_to_bond` and `edge_physics_to_symmetry`.

```cpp
struct WideGate {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  ssot::Dtype dtype;
  std::uint64_t n_stored;
  double buf[64];
};

WideGate build_swap();
WideGate build_toffoli();
WideGate build_cntl_2q(const GateFixture& gate_1q);

struct QnSpinFixture {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  std::int64_t qnum[2];
  std::uint64_t deg[2];
  double block0;
  double block1;
  std::uint64_t n_bonds;
  ssot::BondDir aux_dir;
  std::int64_t aux_qnum;
  bool has_aux;
};

QnSpinFixture build_sz_shalf_qn();
QnSpinFixture build_sp_shalf_qn(const char* aux_dir);
QnSpinFixture build_sn_shalf_qn(const char* aux_dir);
```

Pack Exit keeps both method-map rows `partial`. Case ports are `H / W1 / TF1 / CG1` and `SZ / SP / SN / QZ / QP / QSN`. `phase_shift`, `sqrt_swap`, and `physics::spin(S)` for `S != 1/2` stay unwritten.

## P14 Krylov exp API lock

Playbook-14 (`M3 Krylov Exp Pack`) gap-fills `unitensor_krylov_solve` on `@P_modeling`. Krylov stays the linalg solver. The baseline UniTensor is the vector. The operator is `KrylovHop`. Not a Block site. Not `@P_presentation`.

E1 E2 E3 numbers come from Lanczos_Exp_test.cpp; Arnoldi_test spectra are ARPACK and are not oracles; Arena stays later.

Live path is `Lanczos_Exp_Ut_internal`. `lanczos_gnd_f64` stays. Workspace stays `std::vector` plus the hop's returned buffer.

```cpp
struct KrylovVecResult {
  ssot::ErrorCode code;
  ssot::DenseBufferView y;
  std::shared_ptr<void> keep_alive;
};

KrylovVecResult lanczos_exp_f64(const KrylovHop& hop, const double* tin,
                                std::uint64_t tin_nbytes, double tau,
                                double cvg_crit = 1.0e-10,
                                std::uint64_t maxiter = 100000);

ssot::ErrorCode arnoldi_exchange_f64(const KrylovHop& hop, const double* v_in,
                                     std::uint64_t nbytes, double* v_out);
```

Pack Exit keeps `Lanczos / Arnoldi / Krylov (Band3)` `partial`. Case ports are `K1 / K1b / E1 / E2 / E3 / AX1`. `which=` Arnoldi, `Lanczos_ER`, complex tau, Float / ComplexFloat, and the one-site network tests stay unwritten.

