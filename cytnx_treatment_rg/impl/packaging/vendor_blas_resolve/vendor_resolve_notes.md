# Vendor resolve notes (DRAFT)

- Default Pixi preset: OpenBLAS via `cytnx_resolve_openblas`.
- Future: `cytnx_resolve_mkl(target)` and `cytnx_resolve_cublas(target)` MUST be mutually exclusive with OpenBLAS on the same TU.
- `vendor_host_matrix` / `vendor_device_matrix` kernel subplanes are census skeletons only; not linked by default.
