#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <stdexcept>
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

// Dense TFIM iTEBD integration trace.
// Settings follow example/iTEBD/iTEBD.py.
// Oracle follows pytests/example/iTEBD/iTEBD_test.py.
// Tagged bonds, U1 Heisenberg, and pybind stay outside this trace.

using cytnx::Bond;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::Dtype;

namespace {

constexpr std::uint64_t k_chi = 20;
constexpr double k_j = 1.0;
constexpr double k_hx = 1.0;
constexpr double k_dt = 0.1;
constexpr double k_cvg = 1.0e-10;
constexpr int k_steps = 10000;

UniTensor labeled(const std::vector<Bond>& bonds, const std::vector<std::string>& labels,
                  std::int64_t rowrank, bool is_diag) {
  UniTensor out;
  out.init(bonds, labels, rowrank, Dtype::Float64, cytnx::k_device_cpu, is_diag, "");
  return out;
}

void expect_shape(const UniTensor& value, const std::vector<std::uint64_t>& shape,
                  const char* stage) {
  if (value.shape() != shape) {
    throw error(std::string(stage) + " shape mismatch.");
  }
}

void expect_labels(const UniTensor& value, const std::vector<std::string>& labels,
                   const char* stage) {
  if (value.labels() != labels) {
    throw error(std::string(stage) + " label mismatch.");
  }
}

double itebd_tfim() {
  const char* stage = "hamiltonian";
  try {
    UniTensor sz = cytnx::physics::pauli_z().real();
    UniTensor sx = cytnx::physics::pauli_x().real();
    UniTensor ident = cytnx::eye(2);
    if (sz.dtype() != Dtype::Float64 || sx.dtype() != Dtype::Float64) {
      throw error("hamiltonian Pauli real part is not Float64.");
    }
    if (sz.rank() != 2 || sx.rank() != 2) {
      throw error("hamiltonian Pauli rank is not 2.");
    }
    expect_shape(sz, {2, 2}, "hamiltonian");
    expect_shape(sx, {2, 2}, "hamiltonian");
    if (ident.dtype() != Dtype::Float64) {
      throw error("hamiltonian eye is not Float64.");
    }
    expect_shape(ident, {2, 2}, "hamiltonian");

    UniTensor tf_term = cytnx::linalg::kron(sx, ident) + cytnx::linalg::kron(ident, sx);
    UniTensor zz_term = cytnx::linalg::kron(sz, sz);
    UniTensor ham = k_hx * tf_term + k_j * zz_term;
    tf_term = UniTensor();
    zz_term = UniTensor();
    if (ham.rank() != 2 || ham.shape().size() != 2 || ham.shape()[0] != ham.shape()[1]) {
      throw error("hamiltonian H is not square rank 2 before reshape.");
    }

    UniTensor gate = cytnx::linalg::exp_h(ham, -k_dt);
    gate.reshape_({2, 2, 2, 2});
    ham.reshape_({2, 2, 2, 2});
    expect_shape(gate, {2, 2, 2, 2}, "hamiltonian");
    expect_shape(ham, {2, 2, 2, 2}, "hamiltonian");
    if (gate.rank() != 4 || ham.rank() != 4) {
      throw error("hamiltonian reshape rank is not 4.");
    }

    stage = "mps_init";
    UniTensor site_a = labeled({Bond(k_chi), Bond(2), Bond(k_chi)}, {"a", "0", "b"}, -1, false);
    if (site_a.rank() != 3) throw error("mps_init A rank is not 3.");
    expect_shape(site_a, {k_chi, 2, k_chi}, "mps_init");
    expect_labels(site_a, {"a", "0", "b"}, "mps_init");

    UniTensor site_b = labeled(site_a.bonds(), {"c", "1", "d"}, -1, false);
    site_b.set_rowrank_(1);
    expect_labels(site_b, {"c", "1", "d"}, "mps_init");
    if (site_b.rowrank() != 1) throw error("mps_init B rowrank is not 1.");
    if (site_b.shape() != site_a.shape()) throw error("mps_init B shape differs from A.");

    UniTensor block_b = site_b.get_block_();
    cytnx::random::normal_(block_b, 0.0, 0.2, 0);
    UniTensor block_a = site_a.get_block_();
    cytnx::random::normal_(block_a, 0.0, 0.2, 0);

    UniTensor lam_a = labeled({Bond(k_chi), Bond(k_chi)}, {"b", "c"}, -1, true);
    UniTensor lam_b = labeled({Bond(k_chi), Bond(k_chi)}, {"d", "e"}, -1, true);
    if (!lam_a.is_diag() || !lam_b.is_diag()) {
      throw error("mps_init lambda is not diagonal.");
    }
    if (lam_a.rank() != 2 || lam_b.rank() != 2) {
      throw error("mps_init lambda rank is not 2.");
    }
    expect_labels(lam_a, {"b", "c"}, "mps_init");
    expect_labels(lam_b, {"d", "e"}, "mps_init");
    lam_a.put_block(cytnx::ones({k_chi}));
    lam_b.put_block(cytnx::ones({k_chi}));

    double elast = 0.0;
    for (int step = 0; step < k_steps; ++step) {
      stage = "energy_step";
      site_a.relabel_({"a", "0", "b"});
      site_b.relabel_({"c", "1", "d"});
      lam_a.relabel_({"b", "c"});
      lam_b.relabel_({"d", "e"});

      UniTensor left_a = site_a.contract(lam_a);
      UniTensor right_b = site_b.contract(lam_b);
      UniTensor evolved = left_a.contract(right_b);
      UniTensor lam_left = lam_b.clone();
      lam_left.set_label_("e", "a");
      evolved = lam_left.contract(evolved);
      if (step == 0) {
        const auto labs = evolved.labels();
        bool has_d = false;
        bool has_e = false;
        bool has_0 = false;
        bool has_1 = false;
        for (const std::string& label : labs) {
          if (label == "d") has_d = true;
          if (label == "e") has_e = true;
          if (label == "0") has_0 = true;
          if (label == "1") has_1 = true;
        }
        if (!has_d || !has_e || !has_0 || !has_1) {
          throw error("energy_step contracted labels are incomplete.");
        }
      }

      UniTensor evolved_t = evolved.clone();
      const double norm = evolved.contract(evolved_t).item();
      UniTensor ham_x = evolved.contract(ham);
      ham_x.relabel_({"d", "e", "0", "1"});
      const double numer = evolved_t.contract(ham_x).item();
      const double energy = numer / norm;

      stage = "swap_converge";
      if (std::fabs(energy - elast) < k_cvg) {
        return elast;
      }

      stage = "evolve_truncate";
      elast = energy;
      UniTensor gated = evolved.contract(gate);
      gated.permute_(std::vector<std::string>{"d", "2", "3", "e"});
      gated.set_rowrank_(2);
      std::vector<UniTensor> parts = cytnx::linalg::svd_truncate(gated, k_chi);
      if (parts.size() < 3) throw error("evolve_truncate SVD result count is below 3.");
      if (!parts[0].is_diag()) throw error("evolve_truncate first SVD result is not diagonal.");
      lam_a = parts[0];
      site_a = parts[1];
      site_b = parts[2];
      lam_a.normalize_();
      if (!lam_a.is_diag()) throw error("evolve_truncate normalized lambda is not diagonal.");

      UniTensor lam_inv = 1.0 / lam_b;
      lam_inv.relabel_({"e", "d"});
      site_a = lam_inv.contract(site_a);
      site_b = site_b.contract(lam_inv);

      stage = "swap_converge";
      UniTensor swap_site = site_a;
      site_a = site_b;
      site_b = swap_site;
      UniTensor swap_lam = lam_a;
      lam_a = lam_b;
      lam_b = swap_lam;
    }
    return elast;
  } catch (const std::exception& ex) {
    throw std::runtime_error(std::string(stage) + ": " + ex.what());
  }
}

}  // namespace

TEST(iTEBD, DenseTfimEnergy) {
  const double energy = itebd_tfim();
  EXPECT_LT(std::fabs(energy - (-2.07854514)), 1e-8);
}
