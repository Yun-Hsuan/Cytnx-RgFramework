# Known deferred defects (DRAFT stress trail)

ASCII English only. Log defects discovered during M3 DRAFT Thick JIT pushes
without interrupting the playbook hard order. Fix in a dedicated ASan/ownership
JIT when scheduled — do not silently “fix inside” an unrelated pack.

Status tokens: `DEFER` | `OPEN` | `FIXED`.

---

## DEF-001 — array_matrix_multiply_test ctest teardown abort

- **Symptom:** Under `ctest`, `array_matrix_multiply_test` prints all gtests
  `[ PASSED ]`, completes Global test environment tear-down, then aborts with
  glibc `corrupted size vs. prev_size`. Direct
  `./array_matrix_multiply_test` (same binary, same cwd) usually exits 0.
- **Class:** Heap corruption detected at process teardown (`keep_alive` /
  workspace free), not an assertion failure.
- **Root cause (fixed in Structural Capability Phase 2):**
  1. `memory::nbytes_of` omitted Complex128 (defaulted to 8B/elem).
  2. `memory::materialize` ignored `plan.nbytes` and re-derived size from
     layout via the broken table.
- **Fix:** Complex64/128 sizes in `layout_format_contract.hpp`; `materialize`
  honors `plan.nbytes` via `issue_lease`.
- **Status:** `FIXED` — MS1 ctest `array_matrix_multiply_test` Passed (no teardown abort).
- **Related:** SVD/Gesvd full-VT undersize when `economy=false` and `m < n`
  also patched (VT rows = n). Cross-Port MS2.

## DEF-002 — keep_alive vs DenseBufferView lifetime (discipline)

- **Symptom:** Caller extracts `view.buffer.data` then drops owned result => UAF.
- **Class:** API contract / ownership footgun (not internal double-free).
- **Status:** `OPEN` — document in `.rg` memory_and_effects; ASan multi-step
  harness is the gate (MS3). No silent raw new/delete on these paths.
