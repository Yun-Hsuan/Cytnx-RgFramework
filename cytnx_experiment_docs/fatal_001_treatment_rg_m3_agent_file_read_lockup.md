# fatal_001: Treatment RG M3 Agent File-Read Lock-up

## 0. Classification

This file uses the `fatal_` prefix. It is not a `record_00N` metric audit.
`record_001` through `record_017` stay the consecutive experiment-audit series.
This note records one agent-tooling lock-up that stopped M3 Dense iTEBD
Capability Pack implementation.

HEAD at inspection is still `9bc4dcf4`. No contract was set to AUTHORIZED.
This note does not change `proto/`, `impl/`, or `test/`.

## 1. Verdict

`array_fill_operate`, `array_kron_operate`, and `array_exph_operate` are
independent SITE files. Each SITE already has its own `proto/`, `impl/`, and
`test/` mirror. The infinite file-read loop is not caused by missing
independent SITE files.

The lock-up is an agent-tooling failure. After the three SITE headers existed,
the agent re-read the same `target_node` headers instead of finishing `.trg`
rebuild, CMake digest work, and Cross-Port execution.

## 2. Lawful SITE layout

A SITE is the leaf execution unit inside one PLANE. The lawful SITE is the
owning `PLANE_PRG` `[[sites]]` row plus the paired `.rg` and `.trg`.

Live census on `proto/modeling/modeling_domain_shell.prg`:

| SITE | CKA | role | target_node |
|---|---|---|---|
| `array_fill_operate` | `array.fill.operate` | `DOMAIN_CORE` | `array_fill_operate.hpp` |
| `array_kron_operate` | `array.kron.operate` | `DOMAIN_CORE` | `array_kron_operate.hpp` |
| `array_exph_operate` | `array.exph.operate` | `DOMAIN_CORE` | `array_exph_operate.hpp` |

Live files at inspection:

```text
proto/modeling/array_fill_operate/array_fill_operate.rg
proto/modeling/array_fill_operate/array_fill_operate.trg
impl/modeling/array_fill_operate/array_fill_operate.hpp
impl/modeling/array_fill_operate/array_fill_operate.cpp
test/modeling/array_fill_operate/array_fill_operate_test.cpp

proto/modeling/array_kron_operate/array_kron_operate.rg
impl/modeling/array_kron_operate/array_kron_operate.hpp
impl/modeling/array_kron_operate/array_kron_operate.cpp
test/modeling/array_kron_operate/array_kron_operate_test.cpp

proto/modeling/array_exph_operate/array_exph_operate.rg
impl/modeling/array_exph_operate/array_exph_operate.hpp
impl/modeling/array_exph_operate/array_exph_operate.cpp
test/modeling/array_exph_operate/array_exph_operate_test.cpp
```

`array_kron_operate.trg` and `array_exph_operate.trg` are still absent.
That is incomplete contract work. It is not evidence that the SITE files
were shared or missing.

CMake already lists the three `.cpp` files in `cytnx_modeling` and the three
Cross-Port executables.

## 3. Why the SITE headers stay independent

The three `target_node` headers are short declarations.

`array_fill_operate.hpp` includes `schema_dtype_define.hpp` and
`schema_error_define.hpp`. It declares `eye`, `ones`, and `normal`.
Live SHA-256 is
`3d2800ceb6b8a00b4c50a2033e6096d2103033c28c1ead8af617880c227e3c59`.
That value already matches `array_fill_operate.trg` `source_digest`.

`array_kron_operate.hpp` includes `schema_network_define.hpp`,
`schema_handle_define.hpp`, and `schema_error_define.hpp`. It declares
`KronOwnedResult` and `kron_owned`. Live SHA-256 is
`25ca12c0b74fa1a99a1fee37d83168b59a30e1d4e4537d4d88b131b2dbf9d1ea`.

`array_exph_operate.hpp` includes the same SSOT headers and declares
`ExpHOwnedResult` and `exph_owned`. Live SHA-256 is
`fdab9c602ee2ce7cda026c4573f8059ef26ae98d0a85ce4020ac089c1d3a4024`.

The C++ include graph is one-way from SITE headers to SSOT types.
`array_exph_operate.cpp` includes `array_eigh_operate.hpp` for the
registered PORT `edge_exph_to_eigh`. None of the three SITE headers include
each other. There is no include cycle among fill, kron, and exph.

## 4. Timeline

The interrupted run was implementing
`m3_dense_itebd_cap_deb480da.plan.md`.
`i0-docs-lock` had already written
`## P9 Dense iTEBD capability API lock`.

Census-first order then minted the three SITE rows and wrote `.rg`,
`.hpp`, `.cpp`, and Cross-Port tests as independent files.

For fill, the agent hashed the header once:

```text
sha256sum impl/modeling/array_fill_operate/array_fill_operate.hpp | awk '{print $1}'
```

and wrote `array_fill_operate.trg`, first with `sha256:PENDING_IMPL`.
The live fill digest now matches the header.

Kron and exph implementation files were written next. Turn 351 wrote
`array_kron_operate_test.cpp`. The same assistant batch then wrote the
exph test and rewritten kron tests.

The first inspection after those writes read:

- `impl/modeling/array_kron_operate/array_kron_operate.hpp`
- `impl/modeling/array_exph_operate/array_exph_operate.hpp`
- `impl/modeling/array_fill_operate/array_fill_operate.hpp`
- `impl/modeling/array_eigh_operate/array_eigh_operate.hpp`
- `impl/ssot/schema_handle_define/schema_handle_define.hpp` with `offset=1`, `limit=10`
- the same kron/exph/fill/eigh headers again
- `schema_network_define.hpp` with `offset=32`, `limit=18`
- `schema_layout_define.hpp`
- `schema_handle_define.hpp` with `offset=20`, `limit=12`

That mixed inspection is a one-shot look at `target_node` headers and the
SSOT types they name. It is not required hundreds of times.

The agent then rewrote the fill Cross-Port test twice with the same
contents. Immediately after that rewrite, the reads became a fixed cycle:

```text
array_fill_operate.hpp
array_kron_operate.hpp
array_exph_operate.hpp
```

That cycle ran 165 consecutive times, which is 495 reads of the same three
headers, then one more read of `array_fill_operate.hpp`. The cycle suffix is
496 reads and contains only those three headers. The last recorded read is
`array_fill_operate.hpp`. The session then hit the 500 tool-call cutoff:

```text
Your response was cut off after 500 tool calls, and the calls after that were not run.
```

## 5. Counts

Compaction of the interrupted run records 603 Read requests.

| Path | Parsed Read count |
|---|---|
| `impl/modeling/array_fill_operate/array_fill_operate.hpp` | 171 |
| `impl/modeling/array_kron_operate/array_kron_operate.hpp` | 168 |
| `impl/modeling/array_exph_operate/array_exph_operate.hpp` | 167 |
| `impl/modeling/array_eigh_operate/array_eigh_operate.hpp` | 4 |
| `impl/ssot/schema_handle_define/schema_handle_define.hpp` | 3 |
| `impl/ssot/schema_layout_define/schema_layout_define.hpp` | 3 |
| `impl/ssot/schema_network_define/schema_network_define.hpp` | 2 |

The three SITE headers account for 506 of the 603 reads. The repeated
cycle itself is 495 of those reads.

Each successful read returned the same declaration text. The files were
present, ASCII, and unchanged. No missing-file error, compile error, or
include-cycle error was returned.

## 6. Root cause

The lawful digest rule is: `source_digest` is the SHA-256 of the
`target_node` entry file. For these SITE stems that entry is the `.hpp`.
One hash of each header is enough. One read of each header is enough if
the agent needs line spans.

The agent instead treated the independent headers as a retry surface.
After the headers were already on disk, it kept reading them rather than:

1. writing `array_kron_operate.trg` and `array_exph_operate.trg`
2. rebuilding real SHA-256 digests for those two headers
3. rebuilding `build_graph_compose.trg` if `CMakeLists.txt` bytes changed
4. running F1/F2, K1, and E1

Because each read succeeded and returned the same text, the agent had no
file-system failure to stop on. The loop continued until the tool-call
budget was exhausted.

Missing independent SITE files is not the cause. The files were already
split by SITE. The loop is repeated inspection of those independent files.

## 7. Why this matters for architecture looping

SITE isolation is already the lawful layout. Independent files keep a
SITE failure local to that SITE.

Agent looping over isolated files still consumes one global tool budget.
Isolation of SITE files does not by itself stop repeated identical reads.

A later architecture-looping harness should treat repeated identical reads
of independent SITE files as a lock-up. The stop condition should fire
after a small number of identical successful reads of the same
`target_node`, then continue with the remaining contract work.

The failure class is agent-tooling lock-up, not SITE topology, not missing
independent files, and not a runtime include cycle.

## 8. Residual tree after the lock-up

Still incomplete for this pack:

- `proto/modeling/array_kron_operate/array_kron_operate.trg`
- `proto/modeling/array_exph_operate/array_exph_operate.trg`
- F1/F2, K1, and E1 have not been run on this tree
- `physics_operator_build::build_pauli` still has the Complex128-only signature
- dense `clone_owned`, `item_scalar`, `put_block_owned`,
  `normalize_diag_owned`, and `diag_inv_owned` are not present
- pair-contract diag expansion is not present
- IG-ITEBD Shared smoke is not present

Already present:

- P9 lock text
- independent fill/kron/exph SITE files
- fill `.trg` with matching header digest
- CMake entries for the three new SITE libraries and tests

## 9. Handoff

Do not stamp AUTHORIZED. Do not rewrite `record_001` through `record_017`.
Keep fill, kron, and exph as independent SITE files.

When implementation resumes, hash each `target_node` header once, write the
missing kron and exph `.trg` files, then run the Cross-Port tests. Do not
re-read the same SITE headers as a substitute for that remaining work.

This note does not change numerical kernels.
