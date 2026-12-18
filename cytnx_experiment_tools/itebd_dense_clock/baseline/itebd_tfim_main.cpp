#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "cytnx.hpp"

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

Outcome itebd_tfim(std::uint64_t chi) {
  constexpr double k_j = 1.0;
  constexpr double k_hx = 1.0;
  constexpr double k_dt = 0.1;
  constexpr double k_cvg = 1.0e-10;

  // 1. Real Pauli Z, real Pauli X, eye(2).
  cytnx::Tensor sz = cytnx::physics::pauli("z").real();
  cytnx::Tensor sx = cytnx::physics::pauli("x").real();
  cytnx::Tensor ident = cytnx::eye(static_cast<cytnx::cytnx_uint64>(2));

  // 2. H = Hx * (Kron(Sx,I) + Kron(I,Sx)) + J * Kron(Sz,Sz).
  cytnx::Tensor tf_term = cytnx::linalg::Kron(sx, ident) + cytnx::linalg::Kron(ident, sx);
  cytnx::Tensor zz_term = cytnx::linalg::Kron(sz, sz);
  cytnx::Tensor ham_t = tf_term * k_hx + zz_term * k_j;

  // 3. Gate ExpH(H, -dt). Reshape to {2,2,2,2} and wrap each as a UniTensor.
  cytnx::Tensor gate_t = cytnx::linalg::ExpH(ham_t, -k_dt);
  gate_t.reshape_(std::vector<cytnx::cytnx_uint64>{2, 2, 2, 2});
  ham_t.reshape_(std::vector<cytnx::cytnx_uint64>{2, 2, 2, 2});
  cytnx::UniTensor gate(gate_t);
  cytnx::UniTensor ham(ham_t);

  // 4. A bonds {chi,2,chi}, labels a,0,b, rowrank -1.
  cytnx::UniTensor site_a({cytnx::Bond(chi), cytnx::Bond(2), cytnx::Bond(chi)}, {"a", "0", "b"});

  // 5. B from A's bonds, labels c,1,d, then set_rowrank_(1).
  cytnx::UniTensor site_b(site_a.bonds(), {"c", "1", "d"});
  site_b.set_rowrank_(1);

  // 6. normal_ on B's block, then A's block, in place.
  cytnx::random::normal_(site_b.get_block_(), 0.0, 0.2, 0u);
  cytnx::random::normal_(site_a.get_block_(), 0.0, 0.2, 0u);

  // 7. Diagonal la labels b,c and lb labels d,e, both ones of length chi.
  cytnx::UniTensor lam_a({cytnx::Bond(chi), cytnx::Bond(chi)}, {"b", "c"}, -1, cytnx::Type.Double,
                         cytnx::Device.cpu, true);
  cytnx::UniTensor lam_b({cytnx::Bond(chi), cytnx::Bond(chi)}, {"d", "e"}, -1, cytnx::Type.Double,
                         cytnx::Device.cpu, true);
  lam_a.put_block(cytnx::ones(std::vector<cytnx::cytnx_uint64>{chi}));
  lam_b.put_block(cytnx::ones(std::vector<cytnx::cytnx_uint64>{chi}));

  // 8. Elast = 0. For iter from 0 through 9999.
  double elast = 0.0;
  for (int iter = 0; iter < 10000; ++iter) {
    site_a.relabel_({"a", "0", "b"});
    site_b.relabel_({"c", "1", "d"});
    lam_a.relabel_({"b", "c"});
    lam_b.relabel_({"d", "e"});

    cytnx::UniTensor evolved =
        cytnx::Contract(cytnx::Contract(site_a, lam_a), cytnx::Contract(site_b, lam_b));
    cytnx::UniTensor lam_left = lam_b.relabel("e", "a");
    evolved = cytnx::Contract(lam_left, evolved);

    cytnx::UniTensor evolved_t = evolved.clone();
    const double norm = cytnx::Contract(evolved, evolved_t).item<double>();
    cytnx::UniTensor ham_x = cytnx::Contract(evolved, ham);
    ham_x.relabel_({"d", "e", "0", "1"});
    const double energy = cytnx::Contract(evolved_t, ham_x).item<double>() / norm;

    if (std::fabs(energy - elast) < k_cvg) {
      return Outcome{elast, iter};
    }

    elast = energy;
    cytnx::UniTensor gated = cytnx::Contract(evolved, gate);
    gated.permute_(std::vector<std::string>{"d", "2", "3", "e"});
    gated.set_rowrank_(2);
    std::vector<cytnx::UniTensor> parts = cytnx::linalg::Svd_truncate(gated, chi);
    lam_a = parts[0];
    site_a = parts[1];
    site_b = parts[2];
    lam_a.normalize_();

    cytnx::UniTensor lam_inv = cytnx::linalg::Div(1.0, lam_b);
    lam_inv.relabel_({"e", "d"});
    site_a = cytnx::Contract(lam_inv, site_a);
    site_b = cytnx::Contract(site_b, lam_inv);

    cytnx::UniTensor swap_site = site_a;
    site_a = site_b;
    site_b = swap_site;
    cytnx::UniTensor swap_lam = lam_a;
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
  std::cout << "subject=baseline chi=" << chi_arg << " seconds=" << seconds;
  std::cout.precision(8);
  std::cout << " energy=" << out.energy << " iter=" << out.iter
            << " vmrss_before_kib=" << vmrss_before << " vmhwm_after_kib=" << vmhwm_after
            << " oracle=" << (pass ? "pass" : "fail") << "\n";
  return pass ? 0 : 1;
}
