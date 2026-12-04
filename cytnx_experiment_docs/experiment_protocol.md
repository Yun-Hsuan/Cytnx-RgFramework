# Experiment protocol

- Same reference (baseline at `e28145ac`), same task text, same acceptance criteria, same agent and model for control and treatment. Both groups start with the identical guidance files and no code; the only difference is rg-framework.
- Baseline's `tests/` and `pytests/` are the frozen reference. Both groups may read them and derive expected values from them; each group writes its own tests in its own directory.
- Record per group: configure, build and test results; number of cross-module include edges; files over 800 lines; names violating the naming rule; checker findings (treatment only); elapsed time and cost.
- Before each session verify the injected always-apply rules: baseline and control must show no aise rules; treatment must show all three.
