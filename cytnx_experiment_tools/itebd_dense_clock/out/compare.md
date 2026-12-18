# Dense TFIM iTEBD compare

## Environment

- UTC at run start: 2026-12-18T01:55:44Z
- Kernel: Linux 6.18.33.2-microsoft-standard-WSL2 x86_64
- CPU: Intel(R) Core(TM) Ultra 7 155H
- Logical CPUs: 22
- MemTotal: 16117904 KiB
- OMP_NUM_THREADS: 22 (same value for every process, taken from out/env.txt)
- Baseline compiler: c++ (conda-forge gcc 14.4.0-1) 14.4.0
- Baseline prefix: /home/cloud/.cache/cytnx-baseline-pixi/cytnx-dev-10484667561389559756/envs/default
- Treatment compiler: c++ (conda-forge gcc 14.4.0-7) 14.4.0
- Treatment prefix: /home/cloud/workspace/Cytnx-RgFramework/cytnx_treatment_rg/impl/packaging/env_recipe_define/.pixi/envs/default
- BLAS: OpenBLAS from each subject's own Pixi prefix. No third environment.
- Driver translation units compiled -O3. Product libraries were already Release builds. No AddressSanitizer.

## Method

- Workload: dense TFIM 1D iTEBD. J=1, Hx=1, dt=0.1, normal(mean=0, std=0.2, seed=0), convergence 1e-10, at most 10000 steps.
- chi set: 20, 40, 120, 360. One OS process per subject per chi. chi is not looped inside one process, so VmHWM is that chi only.
- Both subjects execute the same 9-step contraction order. API names follow each library.
- seconds is steady_clock around itebd_tfim() only. VmRSS is read from /proc/self/status immediately before the call. VmHWM is read immediately after.
- chi=20 oracle inside the process: abs(energy - (-2.07854514)) < 1e-8. chi=40, 120, and 360 have no published constant; oracle=pass there means the energy is finite.
- fair=yes requires both exits 0, both oracle=pass, equal iter, and abs energy delta below 1e-8. A fair=no row is not a performance result.
- time_ratio is treatment_s / baseline_s. Below 1 means treatment used less wall time.
- mem_ratio is treatment_vmhwm_kib / baseline_vmhwm_kib. Below 1 means treatment peak VmHWM was smaller.
- Each (subject, chi) cell is one process and one timed call (n=1). There is no discarded warmup iteration of itebd_tfim, and there is no standard deviation.
- The pytest 9.48s line is not a sample. The earlier back-to-back chi 20/40/60 run is not in this table.
- One treatment chi=360 settle under a 180s cap stopped at load1_after=0.76 and did not start the clock. That attempt is not a sample. The recorded treatment chi=360 row is the later settle.

## Calibration

- Before every process, calibrate.sh waits until the 1-minute load average is below 0.50 (poll every 2s, give up after 420s), calls sync, then sleeps 15s. The budget is 420s because a 22-thread job leaves a 1-minute load near 22, and that average needs on the order of 60*ln(22/0.50) seconds of idle time to fall below 0.50.
- The next process is not started until that settle returns success.
- Page cache is not dropped. CPU affinity is not pinned. No other benchmark is launched by this pack during a settle or a clock.

| subject | chi | utc | load1_before | load1_after | waited_s | mem_available_kib | calibration_ok |
| --- | --- | --- | --- | --- | --- | --- | --- |
| baseline | 20 | 2026-12-18T01:55:44Z | 4.58 | 0.36 | 142 | 14775304 | yes |
| treatment | 20 | 2026-12-18T01:58:32Z | 2.09 | 0.36 | 88 | 14771904 | yes |
| baseline | 40 | 2026-12-18T02:00:19Z | 0.36 | 0.28 | 0 | 14770972 | yes |
| treatment | 40 | 2026-12-18T02:00:42Z | 3.62 | 0.38 | 120 | 14831188 | yes |
| baseline | 120 | 2026-12-18T02:03:05Z | 2.11 | 0.36 | 90 | 14824416 | yes |
| treatment | 120 | 2026-12-18T02:05:29Z | 9.94 | 0.38 | 180 | 14793568 | yes |
| baseline | 360 | 2026-12-18T02:09:23Z | 8.90 | 0.37 | 172 | 14774088 | yes |
| treatment | 360 | 2026-12-18T02:19:13Z | 0.32 | 0.25 | 0 | 14732708 | yes |

## Results

| chi | baseline_s | treatment_s | time_ratio | baseline_vmhwm_kib | treatment_vmhwm_kib | mem_ratio | baseline_energy | treatment_energy | abs_energy_delta | iter | fair |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 20 | 6.887966 | 1.452302 | 0.210846 | 16844 | 14324 | 0.850392 | -2.07854515 | -2.07854514 | 1.000e-08 | 172/79 | no |
| 40 | 7.030276 | 4.529182 | 0.644240 | 17132 | 15012 | 0.876255 | -2.07854514 | -2.07854514 | 0.000e+00 | 78/84 | no |
| 120 | 35.418237 | 33.340247 | 0.941330 | 21892 | 21004 | 0.959437 | -2.07854514 | -2.07854514 | 0.000e+00 | 79/84 | no |
| 360 | 130.181665 | 115.175151 | 0.884726 | 77756 | 82932 | 1.066567 | -2.07854514 | -2.07854514 | 0.000e+00 | 84/61 | no |

## Reading

chi=20 is fair=no. Seconds and VmHWM are recorded and are not a performance claim. Recorded iter is baseline 172 and treatment 79. Descriptive seconds per recorded iter: baseline 0.040046, treatment 0.018384. That division is arithmetic on this single run, not a fair performance claim.
chi=40 is fair=no. Seconds and VmHWM are recorded and are not a performance claim. Recorded iter is baseline 78 and treatment 84. Descriptive seconds per recorded iter: baseline 0.090132, treatment 0.053919. That division is arithmetic on this single run, not a fair performance claim.
chi=120 is fair=no. Seconds and VmHWM are recorded and are not a performance claim. Recorded iter is baseline 79 and treatment 84. Descriptive seconds per recorded iter: baseline 0.448332, treatment 0.396908. That division is arithmetic on this single run, not a fair performance claim.
chi=360 is fair=no. Seconds and VmHWM are recorded and are not a performance claim. Recorded iter is baseline 84 and treatment 61. Descriptive seconds per recorded iter: baseline 1.549782, treatment 1.888117. That division is arithmetic on this single run, not a fair performance claim.
