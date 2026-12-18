#!/usr/bin/env python3
"""Read clock lines, calibration logs, and write out/compare.md."""

import pathlib

ROOT = pathlib.Path(__file__).resolve().parent
OUT = ROOT / "out"
CHIS = (20, 40, 120, 360)
SUBJECTS = ("baseline", "treatment")


def parse_line(path):
    text = path.read_text().strip().splitlines()
    if len(text) != 1:
        raise SystemExit(f"{path} does not contain exactly one line")
    fields = {}
    for token in text[0].split():
        key, value = token.split("=", 1)
        fields[key] = value
    return fields


def key_file(path, key):
    if not path.exists():
        return ""
    for line in path.read_text().splitlines():
        if line.startswith(key + "="):
            return line.split("=", 1)[1].strip()
    return ""


def env_value(key):
    return key_file(OUT / "env.txt", key)


def main():
    rows = []
    for chi in CHIS:
        cells = {}
        exits = {}
        for subject in SUBJECTS:
            cells[subject] = parse_line(OUT / f"{subject}_chi{chi}.txt")
            exits[subject] = int((OUT / f"{subject}_chi{chi}.exit").read_text().strip())
        base = cells["baseline"]
        treat = cells["treatment"]
        base_s = float(base["seconds"])
        treat_s = float(treat["seconds"])
        base_m = int(base["vmhwm_after_kib"])
        treat_m = int(treat["vmhwm_after_kib"])
        base_e = float(base["energy"])
        treat_e = float(treat["energy"])
        delta = abs(base_e - treat_e)
        same_iter = base["iter"] == treat["iter"]
        fair = (
            exits["baseline"] == 0
            and exits["treatment"] == 0
            and base["oracle"] == "pass"
            and treat["oracle"] == "pass"
            and same_iter
            and delta < 1e-8
        )
        rows.append(
            {
                "chi": chi,
                "baseline_s": base_s,
                "treatment_s": treat_s,
                "time_ratio": treat_s / base_s,
                "baseline_vmhwm_kib": base_m,
                "treatment_vmhwm_kib": treat_m,
                "mem_ratio": treat_m / base_m,
                "baseline_energy": base_e,
                "treatment_energy": treat_e,
                "abs_energy_delta": delta,
                "iter": base["iter"] if same_iter else f"{base['iter']}/{treat['iter']}",
                "baseline_iter": int(base["iter"]),
                "treatment_iter": int(treat["iter"]),
                "fair": "yes" if fair else "no",
            }
        )

    omp = env_value("omp_num_threads")
    host = OUT / "host.txt"
    lines = [
        "# Dense TFIM iTEBD compare",
        "",
        "## Environment",
        "",
        f"- UTC at run start: {key_file(host, 'utc')}",
        f"- Kernel: {key_file(host, 'uname')}",
        f"- CPU: {key_file(host, 'cpu_model')}",
        f"- Logical CPUs: {key_file(host, 'logical_cpus')}",
        f"- MemTotal: {key_file(host, 'mem_total_kib')} KiB",
        f"- OMP_NUM_THREADS: {omp} (same value for every process, taken from out/env.txt)",
        f"- Baseline compiler: {env_value('baseline_cxx')}",
        f"- Baseline prefix: {env_value('baseline_conda_prefix')}",
        f"- Treatment compiler: {env_value('treatment_cxx')}",
        f"- Treatment prefix: {env_value('treatment_conda_prefix')}",
        "- BLAS: OpenBLAS from each subject's own Pixi prefix. No third environment.",
        "- Driver translation units compiled -O3. Product libraries were already Release builds. No AddressSanitizer.",
        "",
        "## Method",
        "",
        "- Workload: dense TFIM 1D iTEBD. J=1, Hx=1, dt=0.1, normal(mean=0, std=0.2, seed=0), convergence 1e-10, at most 10000 steps.",
        "- chi set: 20, 40, 120, 360. One OS process per subject per chi. chi is not looped inside one process, so VmHWM is that chi only.",
        "- Both subjects execute the same 9-step contraction order. API names follow each library.",
        "- seconds is steady_clock around itebd_tfim() only. VmRSS is read from /proc/self/status immediately before the call. VmHWM is read immediately after.",
        "- chi=20 oracle inside the process: abs(energy - (-2.07854514)) < 1e-8. chi=40, 120, and 360 have no published constant; oracle=pass there means the energy is finite.",
        "- fair=yes requires both exits 0, both oracle=pass, equal iter, and abs energy delta below 1e-8. A fair=no row is not a performance result.",
        "- time_ratio is treatment_s / baseline_s. Below 1 means treatment used less wall time.",
        "- mem_ratio is treatment_vmhwm_kib / baseline_vmhwm_kib. Below 1 means treatment peak VmHWM was smaller.",
        "- Each (subject, chi) cell is one process and one timed call (n=1). There is no discarded warmup iteration of itebd_tfim, and there is no standard deviation.",
        "- The pytest 9.48s line is not a sample. The earlier back-to-back chi 20/40/60 run is not in this table.",
        "- One treatment chi=360 settle under a 180s cap stopped at load1_after=0.76 and did not start the clock. That attempt is not a sample. The recorded treatment chi=360 row is the later settle.",
        "",
        "## Calibration",
        "",
        "- Before every process, calibrate.sh waits until the 1-minute load average is below 0.50 (poll every 2s, give up after 420s), calls sync, then sleeps 15s. The budget is 420s because a 22-thread job leaves a 1-minute load near 22, and that average needs on the order of 60*ln(22/0.50) seconds of idle time to fall below 0.50.",
        "- The next process is not started until that settle returns success.",
        "- Page cache is not dropped. CPU affinity is not pinned. No other benchmark is launched by this pack during a settle or a clock.",
        "",
        "| subject | chi | utc | load1_before | load1_after | waited_s | mem_available_kib | calibration_ok |",
        "| --- | --- | --- | --- | --- | --- | --- | --- |",
    ]
    for chi in CHIS:
        for subject in SUBJECTS:
            cal = OUT / f"cal_{subject}_chi{chi}.txt"
            lines.append(
                "| {subject} | {chi} | {utc} | {before} | {after} | {waited} | {mem} | {ok} |".format(
                    subject=subject,
                    chi=chi,
                    utc=key_file(cal, "utc"),
                    before=key_file(cal, "load1_before"),
                    after=key_file(cal, "load1_after"),
                    waited=key_file(cal, "waited_s"),
                    mem=key_file(cal, "mem_available_kib"),
                    ok=key_file(cal, "calibration_ok"),
                )
            )
    lines.extend(
        [
            "",
            "## Results",
            "",
            "| chi | baseline_s | treatment_s | time_ratio | baseline_vmhwm_kib | treatment_vmhwm_kib | mem_ratio | baseline_energy | treatment_energy | abs_energy_delta | iter | fair |",
            "| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |",
        ]
    )
    for row in rows:
        lines.append(
            "| {chi} | {baseline_s:.6f} | {treatment_s:.6f} | {time_ratio:.6f} | "
            "{baseline_vmhwm_kib} | {treatment_vmhwm_kib} | {mem_ratio:.6f} | "
            "{baseline_energy:.8f} | {treatment_energy:.8f} | {abs_energy_delta:.3e} | "
            "{iter} | {fair} |".format(**row)
        )
    lines.append("")
    lines.append("## Reading")
    lines.append("")
    for row in rows:
        if row["fair"] != "yes":
            base_per = row["baseline_s"] / row["baseline_iter"]
            treat_per = row["treatment_s"] / row["treatment_iter"]
            lines.append(
                f"chi={row['chi']} is fair=no. Seconds and VmHWM are recorded and are not a performance claim. "
                f"Recorded iter is baseline {row['baseline_iter']} and treatment {row['treatment_iter']}. "
                f"Descriptive seconds per recorded iter: baseline {base_per:.6f}, treatment {treat_per:.6f}. "
                f"That division is arithmetic on this single run, not a fair performance claim."
            )
            continue
        time_word = "less" if row["time_ratio"] < 1 else "more"
        mem_word = "smaller" if row["mem_ratio"] < 1 else "larger"
        lines.append(
            f"chi={row['chi']} is fair=yes. Treatment wall time is {row['time_ratio']:.3f} times baseline "
            f"({time_word} wall time when the ratio is below 1). "
            f"Treatment peak VmHWM is {row['mem_ratio']:.3f} times baseline "
            f"({mem_word} peak when the ratio is below 1). iter={row['iter']}."
        )
    lines.append("")
    (OUT / "compare.md").write_text("\n".join(lines))


if __name__ == "__main__":
    main()
