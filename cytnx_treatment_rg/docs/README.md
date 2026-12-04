# Treatment documents

Documents are separated by kind. Each kind has its own subdirectory.

| Category | File | Version | Status |
| --- | --- | --- | --- |
| RFC | `rfc/aise_rfc_1.6.md` | 1.6.2 | ENFORCED |
| RFC | `rfc/aise_rfc_1.7.md` | 1.7.0 | DRAFT |
| Refactoring | `refactoring/refactoring_plan_1.0.md` | 1.0 | DRAFT |

## Versioning rule

- A revision is a new file with the next consecutive number, for example `refactoring_plan_1.1.md` after `refactoring_plan_1.0.md`.
- Superseded files stay in place and are never edited, except to mark their status.
- The number in the file name matches the `Version` line inside the file.
- The RFCs describe the framework rules. The refactoring plan describes how Cytnx is restructured under those rules. Do not mix the two kinds in one file.
