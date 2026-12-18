# Dense TFIM iTEBD clock

English ASCII. Experiment pack only. Not product law.

Subjects are the already-built libraries. This directory has no pixi.toml. Baseline compiles through `cytnx_baseline_snapshot/pixi.toml`. Treatment compiles through `cytnx_treatment_rg/impl/packaging/env_recipe_define/pixi.toml`.

Do not edit either product tree. `test/e2e/itebd_dense_tfim_test.cpp` stays the treatment correctness gate.

## Knobs

`J=1`, `Hx=1`, `dt=0.1`, `normal(mean=0, std=0.2, seed=0)`, convergence `1e-10`, at most 10000 steps. `chi` is argv and only `20`, `40`, `120`, or `360`. One process per subject per chi. `calibrate.sh` runs before every process: wait until the 1-minute load average is below 0.50 (poll every 2s, give up after 420s), `sync`, then sleep 15 seconds. The next process does not start until that settle finishes.

`chi=20` oracle: `abs(energy - (-2.07854514)) < 1e-8`. `chi=40`, `chi=120`, and `chi=360` have no published constant. `compare.py` marks a row `fair=yes` only when both processes exit 0, both `oracle=pass`, `iter` is equal, and `abs(energy_baseline - energy_treatment) < 1e-8`.

## Steps 1-9

Both mains follow this list. Names follow each library.

1. Real Pauli Z, real Pauli X, `eye(2)`.
2. `H = Hx * (Kron(Sx,I) + Kron(I,Sx)) + J * Kron(Sz,Sz)`.
3. Gate `ExpH(H, -dt)`. Reshape gate and `H` to `{2,2,2,2}` and wrap each as a UniTensor.
4. `A` bonds `{chi,2,chi}`, labels `a,0,b`, rowrank `-1`.
5. `B` from `A` bonds, labels `c,1,d`, then `set_rowrank_(1)`.
6. `normal_` on `B`'s block, then on `A`'s block, in place.
7. Diagonal `la` labels `b,c` and `lb` labels `d,e`, both `ones` of length `chi`.
8. `Elast = 0`. For `iter` from 0 through 9999: relabel back to the canonical labels; contract `A,la,B,lb` and the `e->a` lambda; clone; energy from `H`; if `abs(E-Elast) < 1e-10` return `Elast` and this `iter`; else evolve, permute `d,2,3,e`, rowrank 2, truncate to `chi`, normalize the new lambda, absorb `1/lb`, swap sites and lambdas.
9. If the loop finishes, return `Elast` and `iter=10000`.

No print inside the loop. No shape assert on one side only.

## Stdout

```text
subject=<baseline|treatment> chi=<20|40|120|360> seconds=<%.6f> energy=<%.8f> iter=<int> vmrss_before_kib=<int> vmhwm_after_kib=<int> oracle=<pass|fail>
```

`seconds` is `steady_clock` around the call only. `VmRSS` is read immediately before the call. `VmHWM` is read immediately after. Both are the kernel `kB` integers from `/proc/self/status`.

## Run

`run_all.sh` exports `OMP_NUM_THREADS` from `out/env.txt`. For each of chi `20`, `40`, `120`, `360` it calibrates then runs baseline, then calibrates then runs treatment.

`out/compare.md` columns: `chi`, `baseline_s`, `treatment_s`, `time_ratio` (`treatment_s / baseline_s`), `baseline_vmhwm_kib`, `treatment_vmhwm_kib`, `mem_ratio` (`treatment_vmhwm_kib / baseline_vmhwm_kib`), `baseline_energy`, `treatment_energy`, `abs_energy_delta`, `iter`, `fair`.

`time_ratio < 1` means treatment used less wall time. `mem_ratio < 1` means treatment's peak `VmHWM` was smaller. Prose under the table states that only for `fair=yes` rows. A `fair=no` row is not a performance result. The pytest 9.48s line is not a sample.
