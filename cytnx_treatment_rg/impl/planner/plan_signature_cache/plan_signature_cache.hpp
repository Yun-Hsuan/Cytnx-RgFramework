#pragma once
#include <cstdint>
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
#include "impl/planner/layout_backend_negotiate/layout_backend_negotiate.hpp"
namespace cytnx { namespace planner {

inline ssot::PlanHandle get_or_build(const ssot::OpRequestSpec& req) {
  (void)req;
  return ssot::PlanHandle{1};
}

struct NegotiateCacheEntry {
  bool valid;
  bool has_mkl;
  ssot::TensorMeta key;
  NegotiateResult value;
  std::uint64_t hits;
  std::uint64_t computes;
};

inline bool meta_sig_eq(const ssot::TensorMeta& a, const ssot::TensorMeta& b) {
  if (a.rowrank != b.rowrank || a.is_diag != b.is_diag || a.is_braket_form != b.is_braket_form ||
      a.dtype != b.dtype || a.n_bonds != b.n_bonds) {
    return false;
  }
  for (std::uint64_t i = 0; i < a.n_bonds; ++i) {
    if (a.bonds[i].dir != b.bonds[i].dir || a.bonds[i].sym != b.bonds[i].sym ||
        a.bonds[i].dim != b.bonds[i].dim || a.bonds[i].has_qnums != b.bonds[i].has_qnums) {
      return false;
    }
  }
  return true;
}

inline ssot::ErrorCode get_or_negotiate(const ssot::TensorMeta& meta, bool has_mkl_capability,
                                        NegotiateCacheEntry* cache, NegotiateResult* out) {
  if (!out) return ssot::ErrorCode::Invalid;
  if (cache && cache->valid && cache->has_mkl == has_mkl_capability &&
      meta_sig_eq(cache->key, meta)) {
    ++cache->hits;
    *out = cache->value;
    return ssot::ErrorCode::Ok;
  }
  const ssot::ErrorCode ec = negotiate_from_meta(meta, has_mkl_capability, out);
  if (ec != ssot::ErrorCode::Ok) return ec;
  if (cache) {
    cache->valid = true;
    cache->has_mkl = has_mkl_capability;
    cache->key = meta;
    cache->value = *out;
    ++cache->computes;
  }
  return ssot::ErrorCode::Ok;
}

}}  // namespace cytnx::planner
