#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {
namespace linalg {

UniTensor matmul(const UniTensor& left, const UniTensor& right);

}  // namespace linalg
}  // namespace cytnx
