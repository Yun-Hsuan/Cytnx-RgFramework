#include "impl/presentation/facade_public_surface/facade_physics_array/facade_physics_array.hpp"
#include <complex>

namespace cytnx {
namespace physics {

namespace {

UniTensor pauli_matrix(int which) {
  UniTensor out;
  out.init({2, 2}, ssot::Dtype::Complex128, k_device_cpu, true);
  auto* p = static_cast<std::complex<double>*>(out.storage());
  if (which == 0) {
    p[0] = {0.0, 0.0};
    p[1] = {1.0, 0.0};
    p[2] = {1.0, 0.0};
    p[3] = {0.0, 0.0};
  } else if (which == 1) {
    p[0] = {0.0, 0.0};
    p[1] = {0.0, -1.0};
    p[2] = {0.0, 1.0};
    p[3] = {0.0, 0.0};
  } else {
    p[0] = {1.0, 0.0};
    p[1] = {0.0, 0.0};
    p[2] = {0.0, 0.0};
    p[3] = {-1.0, 0.0};
  }
  return out;
}

}  // namespace

UniTensor pauli_x() { return pauli_matrix(0); }
UniTensor pauli_y() { return pauli_matrix(1); }
UniTensor pauli_z() { return pauli_matrix(2); }

UniTensor spin(double s, char component) {
  if (s != 0.5) throw error("spin on this door publishes the spin-1/2 matrices.");
  if (component == 'x' || component == 'X') {
    UniTensor out = pauli_x();
    auto* p = static_cast<std::complex<double>*>(out.storage());
    for (int i = 0; i < 4; ++i) p[i] *= 0.5;
    return out;
  }
  if (component == 'y' || component == 'Y') {
    UniTensor out = pauli_y();
    auto* p = static_cast<std::complex<double>*>(out.storage());
    for (int i = 0; i < 4; ++i) p[i] *= 0.5;
    return out;
  }
  if (component == 'z' || component == 'Z') {
    UniTensor out = pauli_z();
    auto* p = static_cast<std::complex<double>*>(out.storage());
    for (int i = 0; i < 4; ++i) p[i] *= 0.5;
    return out;
  }
  throw error("spin component must be x, y, or z.");
}

}  // namespace physics
}  // namespace cytnx
