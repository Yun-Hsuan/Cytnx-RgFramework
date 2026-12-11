#include <gtest/gtest.h>
#include <string>
#include "impl/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"

// Site mirror for facade_unitensor_store. Behavioral proof lives with the later-group fixture
// in test/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops_test.cpp.

#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

TEST(facade_unitensor_store, PersistenceGapAndPrint) {
  cytnx::UniTensor t;
  t.init({2}, cytnx::ssot::Dtype::Float64);
  t.fill(3.0);
  try {
    t.save("out");
    FAIL();
  } catch (const cytnx::error& err) {
    EXPECT_NE(std::string(err.what()).find("@P_persistence"), std::string::npos);
  }
  t.print_diagram();
  t.print_blocks();
  t.print_block(0);
  EXPECT_DOUBLE_EQ(t.at<double>({0}), 3.0);
}

TEST(facade_unitensor_store, MirrorExists) {
  SUCCEED();
}
