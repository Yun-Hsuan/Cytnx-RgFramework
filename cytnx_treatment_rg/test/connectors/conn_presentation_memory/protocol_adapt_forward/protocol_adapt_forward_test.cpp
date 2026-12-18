#include <cstdint>
#include <gtest/gtest.h>
#include "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"

TEST(conn_presentation_memory, AllocateZeroFillAndLifetime) {
  auto alloc = cytnx::conn_presentation_memory::allocate_bytes(64, true);
  ASSERT_EQ(alloc.code, cytnx::ssot::ErrorCode::Ok);
  ASSERT_NE(alloc.keep_alive, nullptr);
  ASSERT_NE(alloc.lease.data, nullptr);
  ASSERT_EQ(alloc.lease.nbytes, 64u);
  ASSERT_NE(alloc.lease.id, 0u);
  auto* bytes = static_cast<std::uint8_t*>(alloc.lease.data);
  for (std::uint64_t i = 0; i < 64; ++i) EXPECT_EQ(bytes[i], 0);
  bytes[0] = 7;
  bytes[63] = 9;
  EXPECT_EQ(bytes[0], 7);
  EXPECT_EQ(bytes[63], 9);
}

TEST(conn_presentation_memory, KeepAliveDropReleasesOwnership) {
  std::weak_ptr<void> weak;
  {
    auto alloc = cytnx::conn_presentation_memory::allocate_bytes(32, false);
    ASSERT_EQ(alloc.code, cytnx::ssot::ErrorCode::Ok);
    weak = alloc.keep_alive;
    EXPECT_FALSE(weak.expired());
  }
  EXPECT_TRUE(weak.expired());
}

TEST(conn_presentation_memory, NullPoolMaterializeFailsLoud) {
  cytnx::ssot::MemoryArenaPlan plan{};
  plan.nbytes = 16;
  cytnx::ssot::ArenaLease lease{};
  std::shared_ptr<void> null_keep;
  EXPECT_EQ(
      cytnx::conn_presentation_memory::adapt_forward_materialize(plan, null_keep, &lease),
      cytnx::ssot::ErrorCode::Internal);
}
