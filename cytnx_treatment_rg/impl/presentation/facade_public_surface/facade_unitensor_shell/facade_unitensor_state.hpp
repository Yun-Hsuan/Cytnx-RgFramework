#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {

struct UniTensorSector {
  ssot::RankNLayout layout{};
  void* data = nullptr;
  std::uint64_t nbytes = 0;
  std::shared_ptr<void> keep;
  std::vector<std::int64_t> qnums;
  bool signflip = false;
  double value = 0.0;
};

struct UniTensor::State {
  bool initialized = false;
  ssot::TensorMeta meta{};
  ssot::RankNLayout layout{};
  ssot::Dtype dtype = ssot::Dtype::Float64;
  int device = -1;
  void* data = nullptr;
  std::uint64_t nbytes = 0;
  std::shared_ptr<void> keep;
  int uten_kind = 0;
  std::string name;
  std::vector<std::string> labels;
  std::vector<Bond> bonds;
  std::uint64_t rowrank = 0;
  bool is_diag = false;
  bool is_tag = false;
  bool is_braket_form = false;
  std::vector<UniTensorSector> sectors;
};

}  // namespace cytnx
