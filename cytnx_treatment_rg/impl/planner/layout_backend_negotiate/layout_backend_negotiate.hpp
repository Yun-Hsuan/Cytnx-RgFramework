#pragma once
#include <cstddef>
#include <cstdint>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
namespace cytnx { namespace planner {

enum class OpTag : std::uint8_t {
  Matmul = 0,
  Tensordot = 1,
  TensordotDg = 2,
  GemmBatch = 3,
  HostMatmul = 4,
  Permute = 5
};

struct NegotiateResult {
  ssot::VendorKind vendor;
  OpTag op_tag;
  bool use_blas;
};

inline bool meta_is_block(const ssot::TensorMeta& meta) {
  for (std::uint64_t i = 0; i < meta.n_bonds; ++i) {
    if (meta.bonds[i].sym != ssot::SymmetryKind::None) return true;
  }
  return false;
}

inline bool dtype_is_integer(ssot::Dtype d) {
  return d == ssot::Dtype::Int32 || d == ssot::Dtype::Int64 || d == ssot::Dtype::Bool;
}

// Meta class keys for negotiate_from_meta dense table (Dispatch Node Writing Style).
enum class MetaClass : std::uint8_t {
  DiagDense = 0,
  DiagBlock = 1,
  BlockMkl = 2,
  BlockNoMkl = 3,
  DenseInt = 4,
  DenseFloat = 5,
  Count = 6
};

inline MetaClass classify_meta(const ssot::TensorMeta& meta, bool has_mkl_capability) {
  if (meta.is_diag) {
    return meta_is_block(meta) ? MetaClass::DiagBlock : MetaClass::DiagDense;
  }
  if (meta_is_block(meta)) {
    return has_mkl_capability ? MetaClass::BlockMkl : MetaClass::BlockNoMkl;
  }
  return dtype_is_integer(meta.dtype) ? MetaClass::DenseInt : MetaClass::DenseFloat;
}

// VendorKind literals live only in this table. A miss leaves vendor unset.
inline constexpr NegotiateResult k_table[] = {
    {ssot::VendorKind::OpenBlas, OpTag::TensordotDg, true},
    {ssot::VendorKind::OpenBlas, OpTag::TensordotDg, true},
    {ssot::VendorKind::Mkl, OpTag::GemmBatch, false},
    {ssot::VendorKind::OpenBlas, OpTag::Matmul, true},
    {ssot::VendorKind::HostNative, OpTag::HostMatmul, false},
    {ssot::VendorKind::OpenBlas, OpTag::Matmul, true},
    {ssot::VendorKind::HostNative, OpTag::Permute, false},
};
inline constexpr std::size_t k_permute_row = 6;

inline ssot::ErrorCode negotiate_indexed(std::size_t idx, NegotiateResult* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  if (idx >= static_cast<std::size_t>(MetaClass::Count)) return ssot::ErrorCode::Invalid;
  *out = k_table[idx];
  return ssot::ErrorCode::Ok;
}

inline ssot::ErrorCode negotiate_from_meta(const ssot::TensorMeta& meta,
                                           bool has_mkl_capability,
                                           NegotiateResult* out) {
  return negotiate_indexed(
      static_cast<std::size_t>(classify_meta(meta, has_mkl_capability)), out);
}

inline ssot::ErrorCode negotiate_dense_blas(ssot::OpRequestSpec* req) {
  if (!req) return ssot::ErrorCode::Invalid;
  req->layout_a.row_major = true;
  req->layout_b.row_major = true;
  req->layout_out.row_major = true;
  return ssot::ErrorCode::Ok;
}

inline ssot::ErrorCode negotiate_permute(const ssot::TensorMeta& meta,
                                        bool has_hptt_capability,
                                        NegotiateResult* out) {
  (void)meta;
  (void)has_hptt_capability;
  if (!out) return ssot::ErrorCode::Invalid;
  *out = k_table[k_permute_row];
  return ssot::ErrorCode::Ok;
}

inline ssot::ErrorCode negotiate_seeded(ssot::OpKind op, const ssot::TensorMeta& meta,
                                        bool has_mkl_capability, NegotiateResult* out) {
  if (op == ssot::OpKind::Permute) return negotiate_permute(meta, has_mkl_capability, out);
  return negotiate_from_meta(meta, has_mkl_capability, out);
}

}}  // namespace cytnx::planner
