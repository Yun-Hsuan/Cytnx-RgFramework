#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/presentation/facade_public_surface/facade_physics_array/facade_physics_array.hpp"
#include "impl/presentation/facade_public_surface/facade_random_fill/facade_random_fill.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_arith/facade_unitensor_arith.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_layout/facade_unitensor_layout.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.hpp"

using cytnx::Bond;
using cytnx::UniTensor;
using cytnx::ssot::Dtype;

namespace {

long status_kib(const char* key) {
  std::ifstream in("/proc/self/status");
  const std::string prefix = std::string(key) + ":";
  std::string line;
  while (std::getline(in, line)) {
    if (line.compare(0, prefix.size(), prefix) == 0) {
      return std::stol(line.c_str() + prefix.size());
    }
  }
  return -1;
}

struct Outcome {
  double energy;
  int iter;
};

UniTensor labeled(const std::vector<Bond>& bonds, const std::vector<std::string>& labels,
                  std::int64_t rowrank, bool is_diag) {
  UniTensor out;
  out.init(bonds, labels, rowrank, Dtype::Float64, cytnx::k_device_cpu, is_diag, "");
  return out;
}

Outcome itebd_tfim(std::uint64_t chi) {
  constexpr double k_j = 1.0;
  constexpr double k_hx = 1.0;
  constexpr double k_dt = 0.1;
  constexpr double k_cvg = 1.0e-10;

  // 1. Real Pauli Z, real Pauli X, eye(2).
  UniTensor sz = cytnx::physics::pauli_z().real();
  UniTensor sx = cytnx::physics::pauli_x().real();
  UniTensor ident = cytnx::eye(2);

  // 2. H = Hx * (Kron(Sx,I) + Kron(I,Sx)) + J * Kron(Sz,Sz).
  UniTensor tf_term = cytnx::linalg::kron(sx, ident) + cytnx::linalg::kron(ident, sx);
  UniTensor zz_term = cytnx::linalg::kron(sz, sz);
  UniTensor ham = k_hx * tf_term + k_j * zz_term;

  // 3. Gate ExpH(H, -dt). Reshape to {2,2,2,2}. Already UniTensor.
  UniTensor gate = cytnx::linalg::exp_h(ham, -k_dt);
  gate.reshape_({2, 2, 2, 2});
  ham.reshape_({2, 2, 2, 2});

  // 4. A bonds {chi,2,chi}, labels a,0,b, rowrank -1.
  UniTensor site_a = labeled({Bond(chi), Bond(2), Bond(chi)}, {"a", "0", "b"}, -1, false);

  // 5. B from A's bonds, labels c,1,d, then set_rowrank_(1).
  UniTensor site_b = labeled(site_a.bonds(), {"c", "1", "d"}, -1, false);
  site_b.set_rowrank_(1);

  // 6. normal_ on B's block, then A's block, in place.
  UniTensor block_b = site_b.get_block_();
  cytnx::random::normal_(block_b, 0.0, 0.2, 0);
  UniTensor block_a = site_a.get_block_();
  cytnx::random::normal_(block_a, 0.0, 0.2, 0);

  // 7. Diagonal la labels b,c and lb labels d,e, both ones of length chi.
  UniTensor lam_a = labeled({Bond(chi), Bond(chi)}, {"b", "c"}, -1, true);
  UniTensor lam_b = labeled({Bond(chi), Bond(chi)}, {"d", "e"}, -1, true);
  lam_a.put_block(cytnx::ones({chi}));
  lam_b.put_block(cytnx::ones({chi}));

  // 8. Elast = 0. For iter from 0 through 9999.
  double elast = 0.0;
  for (int iter = 0; iter < 10000; ++iter) {
    site_a.relabel_({"a", "0", "b"});
    site_b.relabel_({"c", "1", "d"});
    lam_a.relabel_({"b", "c"});
    lam_b.relabel_({"d", "e"});

    UniTensor evolved = site_a.contract(lam_a).contract(site_b.contract(lam_b));
    UniTensor lam_left = lam_b.clone();
    lam_left.set_label_("e", "a");
    evolved = lam_left.contract(evolved);

    UniTensor evolved_t = evolved.clone();
    const double norm = evolved.contract(evolved_t).item();
    UniTensor ham_x = evolved.contract(ham);
    ham_x.relabel_({"d", "e", "0", "1"});
    const double energy = evolved_t.contract(ham_x).item() / norm;

    if (std::fabs(energy - elast) < k_cvg) {
      return Outcome{elast, iter};
    }

    elast = energy;
    UniTensor gated = evolved.contract(gate);
    gated.permute_(std::vector<std::string>{"d", "2", "3", "e"});
    gated.set_rowrank_(2);
    std::vector<UniTensor> parts = cytnx::linalg::svd_truncate(gated, chi);
    lam_a = parts[0];
    site_a = parts[1];
    site_b = parts[2];
    lam_a.normalize_();

    UniTensor lam_inv = 1.0 / lam_b;
    lam_inv.relabel_({"e", "d"});
    site_a = lam_inv.contract(site_a);
    site_b = site_b.contract(lam_inv);

    UniTensor swap_site = site_a;
    site_a = site_b;
    site_b = swap_site;
    UniTensor swap_lam = lam_a;
    lam_a = lam_b;
    lam_b = swap_lam;
  }

  // 9. If the loop finishes, return Elast and iter=10000.
  return Outcome{elast, 10000};
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) {
    return 2;
  }
  const int chi_arg = std::atoi(argv[1]);
  if (chi_arg != 20 && chi_arg != 40 && chi_arg != 120 && chi_arg != 360) {
    return 2;
  }
  const auto chi = static_cast<std::uint64_t>(chi_arg);

  const long vmrss_before = status_kib("VmRSS");
  const auto t0 = std::chrono::steady_clock::now();
  const Outcome out = itebd_tfim(chi);
  const auto t1 = std::chrono::steady_clock::now();
  const long vmhwm_after = status_kib("VmHWM");
  const double seconds = std::chrono::duration<double>(t1 - t0).count();

  const bool finite = std::isfinite(out.energy);
  bool pass = finite;
  if (chi_arg == 20) {
    pass = finite && std::fabs(out.energy - (-2.07854514)) < 1e-8;
  }
  std::cout.setf(std::ios::fixed);
  std::cout.precision(6);
  std::cout << "subject=treatment chi=" << chi_arg << " seconds=" << seconds;
  std::cout.precision(8);
  std::cout << " energy=" << out.energy << " iter=" << out.iter
            << " vmrss_before_kib=" << vmrss_before << " vmhwm_after_kib=" << vmhwm_after
            << " oracle=" << (pass ? "pass" : "fail") << "\n";
  return pass ? 0 : 1;
}
