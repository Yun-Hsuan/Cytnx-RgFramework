#pragma once
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {
namespace network_order {

std::string search_order(const std::vector<UniTensor>& tensors,
                         const std::vector<std::string>& names);

}  // namespace network_order
}  // namespace cytnx
