# Slice-2 Tier-0 freeze checklist v1

English ASCII. Agents MUST NOT set `state = "AUTHORIZED"` or forge `human_audit`.

## Preconditions (A_draft handoff)

- [ ] Part 3 skills loaded for any last contract touch (shared-gate, prg, rg, trg)
- [ ] SPACE census reviewed (`proto/root_space_bind.prg`) including hubs and ssot_bindings
- [ ] Matmul `.rg` has no `impl/memory_layout/**` whitelist
- [ ] Connector opaque API closed (no Domain memory types on public connector `.hpp`)
- [ ] `rg 'impl/memory_layout/' impl/modeling` empty
- [ ] `tools/pair_scan_rg_trg.sh` reports `pair_scan_orphans=0`
- [ ] Touched `.trg` use real `sha256:` digests (not handoff with PENDING_IMPL)
- [ ] Pixi gtest: `[  PASSED  ] 8 tests.`
- [ ] Optional: `test/e2e/matmul_pixi_trace.sh` exits 0

## Tier-0 only

- [ ] Human sets `state = "AUTHORIZED"` and non-PENDING `human_audit` on reviewed contracts
- [ ] After stamp: `delta(proto/) == 0` until reopen
