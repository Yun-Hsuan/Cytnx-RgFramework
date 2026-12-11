#include <gtest/gtest.h>
#include <cstdint>
#include <memory>
#include <vector>
#include "impl/connectors/conn_modeling_backend/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/connectors/conn_modeling_planner/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/planner/plan_signature_cache/plan_signature_cache.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_network_define/schema_network_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

using cytnx::planner::NegotiateCacheEntry;
using cytnx::planner::get_or_negotiate;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;
using cytnx::ssot::ErrorCode;
using cytnx::ssot::RankNLayout;
using cytnx::ssot::OpRequestSpec;
using cytnx::ssot::SymmetryKind;
using cytnx::ssot::TensorMeta;

TEST(ArenaReuseHarness, ColdOnceHotLoopLeaseStable) {
  std::vector<double> a{1.0, 2.0, 3.0, 4.0};
  std::vector<double> b{5.0, 6.0, 7.0, 8.0};
  OpRequestSpec req{};
  req.dtype_a = Dtype::Float64;
  req.dtype_b = Dtype::Float64;
  req.dtype_out = Dtype::Float64;
  req.layout_a = cytnx::ssot::contiguous_rank2(2, 2);
  req.layout_b = cytnx::ssot::contiguous_rank2(2, 2);
  req.layout_out = cytnx::ssot::contiguous_rank2(2, 2);
  req.a = a.data();
  req.b = b.data();
  req.out = nullptr;
  req.has_op_kind_seed = true;
  req.op_kind_seed = cytnx::ssot::OpKind::Matmul;

  cytnx::ssot::ColdPlanResult cold{};
  std::shared_ptr<void> keep;
  ASSERT_EQ(cytnx::conn_modeling_planner::adapt_forward_cold(req, &cold, &keep),
            ErrorCode::Ok);
  void* const lease_data = cold.lease.data;
  const std::uint64_t lease_id = cold.lease.id;
  const std::uint64_t plan_id = cold.handle.id;
  ASSERT_NE(lease_data, nullptr);

  TensorMeta meta{};
  meta.rowrank = 1;
  meta.is_diag = false;
  meta.dtype = Dtype::Float64;
  meta.n_bonds = 2;
  meta.bonds[0] = {BondDir::Regular, SymmetryKind::None, 2, false};
  meta.bonds[1] = {BondDir::Regular, SymmetryKind::None, 2, false};

  NegotiateCacheEntry cache{};
  cache.valid = false;
  cache.hits = 0;
  cache.computes = 0;
  cytnx::planner::NegotiateResult neg0{};
  ASSERT_EQ(get_or_negotiate(meta, false, &cache, &neg0), ErrorCode::Ok);
  ASSERT_EQ(cache.computes, 1u);

  constexpr int k_hot = 32;
  for (int i = 0; i < k_hot; ++i) {
    ASSERT_EQ(cytnx::conn_modeling_backend::adapt_forward_hot(
                  cold.req, cold.lease, cold.schedule),
              ErrorCode::Ok);
    EXPECT_EQ(cold.lease.data, lease_data);
    EXPECT_EQ(cold.lease.id, lease_id);
    EXPECT_EQ(cold.handle.id, plan_id);
    cytnx::planner::NegotiateResult neg{};
    EXPECT_EQ(get_or_negotiate(meta, false, &cache, &neg), ErrorCode::Ok);
    EXPECT_EQ(neg.vendor, neg0.vendor);
    EXPECT_EQ(neg.op_tag, neg0.op_tag);
  }
  EXPECT_EQ(cache.computes, 1u);
  EXPECT_EQ(cache.hits, static_cast<std::uint64_t>(k_hot));

  auto* c = static_cast<double*>(cold.lease.data);
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
}
