#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {
namespace algo {

UniTensor sort(const UniTensor& value);
UniTensor concatenate(const UniTensor& left, const UniTensor& right);
UniTensor vstack(const UniTensor& left, const UniTensor& right);
UniTensor hstack(const UniTensor& left, const UniTensor& right);

}  // namespace algo
}  // namespace cytnx
