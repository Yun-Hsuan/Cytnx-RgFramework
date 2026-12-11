#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

UniTensor ncon(const std::vector<UniTensor>& tensor_list,
               const std::vector<std::vector<std::int64_t>>& connect_list,
               bool check_network = false, bool optimize = false,
               std::vector<std::int64_t> cont_order = {},
               const std::vector<std::string>& out_labels = {});

}  // namespace cytnx
