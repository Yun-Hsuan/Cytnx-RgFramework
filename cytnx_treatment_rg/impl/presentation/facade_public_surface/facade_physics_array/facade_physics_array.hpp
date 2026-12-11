#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {
namespace physics {

UniTensor pauli_x();
UniTensor pauli_y();
UniTensor pauli_z();
UniTensor spin(double s, char component);

}  // namespace physics
}  // namespace cytnx
