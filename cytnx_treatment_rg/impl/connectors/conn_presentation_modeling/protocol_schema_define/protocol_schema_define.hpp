#pragma once
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_layout_define/schema_layout_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace conn_presentation_modeling {

struct ArrangeWire {
  ssot::ErrorCode code;
  std::vector<double> data;
  std::uint64_t rows;
  std::uint64_t cols;
};

struct FactorWire {
  ssot::ErrorCode code;
  ssot::Dtype dtype;
  ssot::Dtype aux_dtype;
  ssot::RankNLayout layout_u;
  ssot::RankNLayout layout_s;
  ssot::RankNLayout layout_vt;
  void* u;
  void* s;
  void* vt;
  std::uint64_t u_nbytes;
  std::uint64_t s_nbytes;
  std::uint64_t vt_nbytes;
  std::shared_ptr<void> keep_alive;
};

struct MatmulWire {
  ssot::ErrorCode code;
  ssot::Dtype dtype;
  ssot::RankNLayout layout;
  void* data;
  std::uint64_t nbytes;
  std::shared_ptr<void> keep_alive;
};

struct ContractWire {
  ssot::ErrorCode code;
  ssot::Dtype dtype;
  ssot::TensorMeta meta;
  void* data;
  std::uint64_t nbytes;
  std::shared_ptr<void> keep_alive;
  std::vector<double> values;
  std::vector<std::int64_t> qnums;
  std::vector<std::uint64_t> degs;
};

struct BlockPack {
  ssot::TensorMeta meta;
  std::vector<std::int64_t> qnums;
  std::vector<std::uint64_t> degs;
  std::vector<double> fills;
  std::vector<std::string> labels;
};

struct FermionPack {
  ssot::TensorMeta meta;
  std::vector<std::uint64_t> i;
  std::vector<std::uint64_t> j;
  std::vector<std::uint64_t> k;
  std::vector<double> values;
  std::vector<std::string> labels;
};

}  // namespace conn_presentation_modeling
}  // namespace cytnx
