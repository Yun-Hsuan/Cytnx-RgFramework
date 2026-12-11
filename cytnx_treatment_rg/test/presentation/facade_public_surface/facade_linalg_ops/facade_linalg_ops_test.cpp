#include <gtest/gtest.h>
#include <cmath>
#include <complex>
#include <cstdint>
#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_wrap/facade_unitensor_wrap.hpp"
#include "impl/presentation/facade_public_surface/facade_array_factory/facade_array_factory.hpp"
#include "impl/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.hpp"
#include "impl/presentation/facade_public_surface/facade_random_fill/facade_random_fill.hpp"
#include "impl/presentation/facade_public_surface/facade_physics_array/facade_physics_array.hpp"
#include "impl/presentation/facade_public_surface/facade_linop_apply/facade_linop_apply.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_access/facade_unitensor_access.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_convert/facade_unitensor_convert.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_block/facade_unitensor_block.hpp"

// Later-group gaps: svd factor layout and eigh triangle stay named for human review.
// IO stays a named gap until @P_persistence exists.
// GPU pointers stay a named gap while Device is CPU only.
// get_v2 stays inactive.
// vsplit and hsplit stay named gaps on this door.
// Mixed-dtype concatenate stays a named gap.

using cytnx::LinOp;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::ssot::Dtype;

TEST(FacadeLaterGroups, FactoriesAndAlgo) {
  UniTensor z = cytnx::zeros({2, 2});
  EXPECT_DOUBLE_EQ(z.at<double>({1, 1}), 0.0);
  UniTensor o = cytnx::ones({3});
  EXPECT_EQ(o.size(), 3u);
  EXPECT_DOUBLE_EQ(o.at<double>({2}), 1.0);
  UniTensor e = cytnx::eye(2);
  EXPECT_DOUBLE_EQ(e.at<double>({0, 0}), 1.0);
  EXPECT_DOUBLE_EQ(e.at<double>({0, 1}), 0.0);
  UniTensor id = cytnx::identity(2);
  EXPECT_DOUBLE_EQ(id.at<double>({1, 1}), 1.0);
  UniTensor a = cytnx::arange(0.0, 3.0, 1.0);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_DOUBLE_EQ(a.at<double>({2}), 2.0);
  UniTensor ls = cytnx::linspace(0.0, 1.0, 3);
  EXPECT_DOUBLE_EQ(ls.at<double>({2}), 1.0);

  UniTensor s = cytnx::algo::sort(a);
  EXPECT_EQ(s.size(), 3u);
  UniTensor cat = cytnx::algo::concatenate(a, a);
  EXPECT_EQ(cat.size(), 6u);
}

TEST(FacadeLaterGroups, LinalgOpsAndWrappers) {
  UniTensor left;
  left.init({2, 2}, Dtype::Float64);
  auto* p = static_cast<double*>(left.storage());
  p[0] = 1;
  p[1] = 2;
  p[2] = 3;
  p[3] = 4;
  UniTensor right = left.clone();
  UniTensor g = cytnx::linalg::gemm(1.0, left, right);
  EXPECT_EQ(g.dtype(), Dtype::Float64);
  auto* c = static_cast<double*>(g.storage());
  EXPECT_DOUBLE_EQ(c[0], 7.0);
  EXPECT_DOUBLE_EQ(c[1], 10.0);
  EXPECT_DOUBLE_EQ(c[2], 15.0);
  EXPECT_DOUBLE_EQ(c[3], 22.0);

  UniTensor d = cytnx::linalg::det(left);
  EXPECT_EQ(d.size(), 1u);

  UniTensor v;
  v.init({2}, Dtype::Float64);
  static_cast<double*>(v.storage())[0] = 1.0;
  static_cast<double*>(v.storage())[1] = 2.0;
  UniTensor dt = cytnx::linalg::dot(v, v);
  EXPECT_DOUBLE_EQ(dt.item(), 5.0);

  EXPECT_DOUBLE_EQ(left.norm(), std::sqrt(1.0 + 4.0 + 9.0 + 16.0));
  EXPECT_DOUBLE_EQ(left.max(), 4.0);
  EXPECT_DOUBLE_EQ(left.min(), 1.0);
  EXPECT_DOUBLE_EQ(left.trace().item(), 5.0);
  UniTensor traced = left.clone();
  traced.trace_(0, 1);
  EXPECT_EQ(traced.rank(), 0u);
  EXPECT_DOUBLE_EQ(traced.item(), 5.0);
  EXPECT_DOUBLE_EQ(left.trace().item(), 5.0);
  // SVD factor layout stays named for human review; member svd now returns baseline packing.
  auto svd_out = left.svd();
  ASSERT_GE(svd_out.size(), 1u);
  EXPECT_EQ(svd_out[0].size(), 2u);
  // eigh triangle convention stays named for human review; member eigh now returns baseline packing.
  auto eigh_out = left.eigh();
  ASSERT_GE(eigh_out.size(), 1u);
  EXPECT_EQ(eigh_out[0].size(), 2u);

  const void* inv_before = left.storage();
  const double src0 = left.at<double>({0, 0});
  UniTensor inv_out = left.inv();
  EXPECT_EQ(left.storage(), inv_before);
  EXPECT_DOUBLE_EQ(left.at<double>({0, 0}), src0);
  left.inv_();
  EXPECT_EQ(left.storage(), inv_before);
  EXPECT_DOUBLE_EQ(left.at<double>({0, 0}), 1.0);

  UniTensor pw;
  pw.init({2}, Dtype::Float64);
  static_cast<double*>(pw.storage())[0] = 2.0;
  static_cast<double*>(pw.storage())[1] = 3.0;
  const void* pow_before = pw.storage();
  UniTensor powered = pw.pow(2.0);
  EXPECT_EQ(pw.storage(), pow_before);
  EXPECT_DOUBLE_EQ(pw.at<double>({0}), 2.0);
  pw.pow_(2.0);
  EXPECT_EQ(pw.storage(), pow_before);
  EXPECT_DOUBLE_EQ(pw.at<double>({0}), 4.0);

  UniTensor r;
  r.init({2}, Dtype::Float64);
  static_cast<double*>(r.storage())[0] = 5.0;
  const void* conj_before = r.storage();
  UniTensor conj_out = r.conj();
  EXPECT_EQ(r.storage(), conj_before);
  EXPECT_DOUBLE_EQ(r.at<double>({0}), 5.0);
  r.conj_();
  EXPECT_EQ(r.storage(), conj_before);
  EXPECT_DOUBLE_EQ(r.at<double>({0}), 5.0);

  UniTensor z;
  z.init({2}, Dtype::Complex128);
  auto* zp = static_cast<std::complex<double>*>(z.storage());
  zp[0] = {1.0, 2.0};
  zp[1] = {3.0, -4.0};
  const void* z_before = z.storage();
  z.conj_();
  EXPECT_EQ(z.storage(), z_before);
  EXPECT_DOUBLE_EQ(static_cast<std::complex<double>*>(z.storage())[0].imag(), -2.0);

  UniTensor iv;
  iv.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(iv.storage())[0] = 2;
  static_cast<std::int64_t*>(iv.storage())[1] = 4;
  iv.inv_();
  EXPECT_EQ(iv.dtype(), Dtype::Float64);
  iv.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(iv.storage())[0] = 2;
  static_cast<std::int64_t*>(iv.storage())[1] = 4;
  iv.pow_(2.0);
  EXPECT_EQ(iv.dtype(), Dtype::Float64);

  UniTensor tr = left.transpose();
  EXPECT_EQ(tr.shape()[0], 2u);
  const void* before_t = left.storage();
  UniTensor alias = left;
  left.transpose_();
  EXPECT_EQ(left.storage(), before_t);
  EXPECT_TRUE(alias.same_data(left));
}


TEST(FacadeLaterGroups, InvmIdentityAndValues) {
  UniTensor m;
  m.init({2, 2}, Dtype::Float64);
  auto* p = static_cast<double*>(m.storage());
  p[0] = 1.0;
  p[1] = 2.0;
  p[2] = 3.0;
  p[3] = 4.0;
  const void* before = m.storage();
  UniTensor out = m.inv_m();
  EXPECT_EQ(m.storage(), before);
  EXPECT_DOUBLE_EQ(m.at<double>({0, 0}), 1.0);
  EXPECT_NEAR(out.at<double>({0, 0}), -2.0, 1e-12);
  EXPECT_NEAR(out.at<double>({0, 1}), 1.0, 1e-12);
  EXPECT_NEAR(out.at<double>({1, 0}), 1.5, 1e-12);
  EXPECT_NEAR(out.at<double>({1, 1}), -0.5, 1e-12);
  m.inv_m_();
  EXPECT_EQ(m.storage(), before);
  EXPECT_NEAR(m.at<double>({0, 0}), -2.0, 1e-12);
  EXPECT_NEAR(m.at<double>({1, 1}), -0.5, 1e-12);

  UniTensor eye3;
  eye3.init({3, 3}, Dtype::Float64);
  auto* e = static_cast<double*>(eye3.storage());
  for (int i = 0; i < 9; ++i) e[i] = 0.0;
  e[0] = 1.0;
  e[4] = 1.0;
  e[8] = 1.0;
  const void* eye_before = eye3.storage();
  eye3.inv_m_();
  EXPECT_EQ(eye3.storage(), eye_before);
  EXPECT_NEAR(eye3.at<double>({0, 0}), 1.0, 1e-12);
  EXPECT_NEAR(eye3.at<double>({1, 1}), 1.0, 1e-12);
  EXPECT_NEAR(eye3.at<double>({2, 2}), 1.0, 1e-12);

  UniTensor iv;
  iv.init({2, 2}, Dtype::Int64);
  auto* ip = static_cast<std::int64_t*>(iv.storage());
  ip[0] = 1;
  ip[1] = 0;
  ip[2] = 0;
  ip[3] = 1;
  iv.inv_m_();
  EXPECT_EQ(iv.dtype(), Dtype::Float64);
}

TEST(FacadeLaterGroups, ResidualAlgebraIdentity) {
  UniTensor ex;
  ex.init({2}, Dtype::Float64);
  static_cast<double*>(ex.storage())[0] = 0.0;
  static_cast<double*>(ex.storage())[1] = 1.0;
  const void* exp_before = ex.storage();
  UniTensor exp_out = ex.exp();
  EXPECT_EQ(ex.storage(), exp_before);
  EXPECT_DOUBLE_EQ(ex.at<double>({0}), 0.0);
  ex.exp_();
  EXPECT_EQ(ex.storage(), exp_before);
  EXPECT_NEAR(ex.at<double>({0}), 1.0, 1e-12);
  EXPECT_EQ(exp_out.size(), 2u);

  UniTensor ab;
  ab.init({2}, Dtype::Float64);
  static_cast<double*>(ab.storage())[0] = -3.0;
  static_cast<double*>(ab.storage())[1] = 4.0;
  const void* abs_before = ab.storage();
  ab.abs_();
  EXPECT_EQ(ab.storage(), abs_before);
  EXPECT_DOUBLE_EQ(ab.at<double>({0}), 3.0);

  UniTensor ie;
  ie.init({2}, Dtype::Int64);
  static_cast<std::int64_t*>(ie.storage())[0] = 0;
  static_cast<std::int64_t*>(ie.storage())[1] = 1;
  ie.exp_();
  EXPECT_EQ(ie.dtype(), Dtype::Float64);
  EXPECT_NEAR(ie.at<double>({0}), 1.0, 1e-12);

  UniTensor zp;
  zp.init({1}, Dtype::Complex128);
  static_cast<std::complex<double>*>(zp.storage())[0] = {2.0, 0.0};
  const void* zp_before = zp.storage();
  zp.pow_(2.0);
  EXPECT_EQ(zp.storage(), zp_before);
  EXPECT_NEAR(static_cast<std::complex<double>*>(zp.storage())[0].real(), 4.0, 1e-12);

  UniTensor za;
  za.init({1}, Dtype::Complex128);
  static_cast<std::complex<double>*>(za.storage())[0] = {3.0, 4.0};
  za.abs_();
  EXPECT_EQ(za.dtype(), Dtype::Float64);
  EXPECT_NEAR(za.at<double>({0}), 5.0, 1e-12);

  UniTensor bu;
  bu.init({2}, Dtype::Bool);
  static_cast<std::uint8_t*>(bu.storage())[0] = 1;
  static_cast<std::uint8_t*>(bu.storage())[1] = 0;
  const void* bu_before = bu.storage();
  bu.abs_();
  EXPECT_EQ(bu.storage(), bu_before);
  EXPECT_EQ(static_cast<std::uint8_t*>(bu.storage())[0], 1);

  cytnx::Bond b0(4, cytnx::ssot::BondDir::Regular, {cytnx::Symmetry::u1()}, {{-1, 1}, {2, 2}});
  cytnx::Bond b1(4, cytnx::ssot::BondDir::Regular, {cytnx::Symmetry::u1()}, {{-1, 1}, {2, 2}});
  UniTensor blk;
  blk.init({b0, b1}, {"a", "b"}, 1, Dtype::Float64, cytnx::k_device_cpu, true, "");
  ASSERT_TRUE(blk.is_blockform());
  ASSERT_GT(blk.n_blocks(), 0u);
  UniTensor sector = blk.get_block(0);
  sector.fill(2.0);
  blk.put_block(sector, 0);
  const void* sector_before = blk.get_block_(0).storage();
  blk.inv_();
  EXPECT_EQ(blk.get_block_(0).storage(), sector_before);
  EXPECT_NEAR(blk.get_block(0).at<double>({0}), 0.5, 1e-12);
}

TEST(FacadeLaterGroups, LabelsBlocksRandomPhysicsLinOp) {
  UniTensor t;
  t.init_by_bonds({2, 3});
  t.set_labels({"a", "b"});
  ASSERT_EQ(t.labels().size(), 2u);
  EXPECT_EQ(t.labels()[0], "a");
  t.set_rowrank_(1);
  EXPECT_EQ(t.rowrank(), 1u);
  UniTensor block = t.get_block();
  EXPECT_FALSE(t.same_data(block));
  UniTensor view = t.get_block_();
  EXPECT_TRUE(t.same_data(view));
  t.put_block(block);

  UniTensor n = cytnx::random::normal({4}, 0.0, 1.0, 7);
  EXPECT_EQ(n.size(), 4u);
  UniTensor u = cytnx::random::uniform({4}, 0.0, 1.0, 7);
  EXPECT_EQ(u.size(), 4u);

  UniTensor px = cytnx::physics::pauli_x();
  EXPECT_EQ(px.shape()[0], 2u);
  UniTensor sz = cytnx::physics::spin(0.5, 'z');
  EXPECT_EQ(sz.dtype(), Dtype::Complex128);

  LinOp op([](const UniTensor& x) { return x.clone(); }, 4);
  UniTensor applied = op.apply(n);
  EXPECT_EQ(applied.size(), 4u);

  EXPECT_THROW(t.save("out"), error);
  EXPECT_THROW(t.gpu_ptr(), error);
}

namespace {

UniTensor mat22(double a, double b, double c, double d) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  auto* p = static_cast<double*>(t.storage());
  p[0] = a;
  p[1] = b;
  p[2] = c;
  p[3] = d;
  return t;
}

UniTensor vec2(double a, double b) {
  UniTensor t;
  t.init({2}, Dtype::Float64);
  static_cast<double*>(t.storage())[0] = a;
  static_cast<double*>(t.storage())[1] = b;
  return t;
}

}  // namespace

TEST(FacadeLaterGroups, FreeArithmeticAndInplace) {
  UniTensor a = vec2(1.0, 2.0);
  UniTensor b = vec2(3.0, 4.0);
  UniTensor s = cytnx::linalg::add(a, b);
  EXPECT_DOUBLE_EQ(s.at<double>({0}), 4.0);
  EXPECT_DOUBLE_EQ(a.at<double>({0}), 1.0);
  UniTensor sc = cytnx::linalg::add(a, 2.0);
  EXPECT_DOUBLE_EQ(sc.at<double>({1}), 4.0);
  UniTensor md = cytnx::linalg::mod(vec2(5.0, 7.0), vec2(3.0, 4.0));
  EXPECT_DOUBLE_EQ(md.at<double>({0}), 2.0);
  UniTensor cp = cytnx::linalg::cpr(a, a);
  EXPECT_EQ(cp.dtype(), Dtype::Bool);
  const void* before = a.storage();
  cytnx::linalg::i_add(a, b);
  EXPECT_EQ(a.storage(), before);
  EXPECT_DOUBLE_EQ(a.at<double>({0}), 4.0);
  UniTensor p = cytnx::linalg::add(a, b);
  EXPECT_DOUBLE_EQ(p.at<double>({0}), 7.0);
  UniTensor pm = a % b;
  EXPECT_EQ(pm.size(), 2u);
}

TEST(FacadeLaterGroups, UnaryReductionDoors) {
  UniTensor m = mat22(1.0, 2.0, 3.0, 4.0);
  EXPECT_NEAR(cytnx::linalg::det(m).item(), -2.0, 1e-10);
  UniTensor inv = cytnx::linalg::inv_m(m);
  EXPECT_NEAR(inv.at<double>({0, 0}), -2.0, 1e-12);
  UniTensor work = m.clone();
  const void* before = work.storage();
  cytnx::linalg::inv_m_(work);
  EXPECT_EQ(work.storage(), before);
  UniTensor nrm = cytnx::linalg::norm_tensor(m);
  EXPECT_EQ(nrm.size(), 1u);
  EXPECT_NEAR(static_cast<double>(cytnx::linalg::norm(m)), m.norm(), 1e-12);
  EXPECT_NEAR(cytnx::linalg::sum(m).item(), 10.0, 1e-12);
  EXPECT_NEAR(cytnx::linalg::max(m).item(), 4.0, 1e-12);
  EXPECT_NEAR(cytnx::linalg::min(m).item(), 1.0, 1e-12);
  EXPECT_NEAR(cytnx::linalg::trace(m).item(), 5.0, 1e-12);
  UniTensor e = cytnx::linalg::exp(vec2(0.0, 1.0));
  EXPECT_NEAR(e.at<double>({0}), 1.0, 1e-12);
  UniTensor ef = cytnx::linalg::expf(vec2(0.0, 1.0));
  EXPECT_EQ(ef.dtype(), Dtype::Float32);
  UniTensor ab = cytnx::linalg::abs(vec2(-3.0, 4.0));
  EXPECT_DOUBLE_EQ(ab.at<double>({0}), 3.0);
}

TEST(FacadeLaterGroups, ProductDoors) {
  UniTensor left = mat22(1.0, 2.0, 3.0, 4.0);
  UniTensor right = mat22(5.0, 6.0, 7.0, 8.0);
  UniTensor prod = cytnx::linalg::matmul(left, right);
  auto* c = static_cast<double*>(prod.storage());
  EXPECT_DOUBLE_EQ(c[0], 19.0);
  EXPECT_DOUBLE_EQ(c[1], 22.0);
  EXPECT_DOUBLE_EQ(c[2], 43.0);
  EXPECT_DOUBLE_EQ(c[3], 50.0);
  UniTensor dg = cytnx::linalg::matmul_dg(left, vec2(2.0, 3.0));
  EXPECT_DOUBLE_EQ(dg.at<double>({0, 0}), 2.0);
  EXPECT_DOUBLE_EQ(dg.at<double>({0, 1}), 6.0);
  UniTensor row = cytnx::linalg::matmul_dg(vec2(2.0, 3.0), left);
  EXPECT_DOUBLE_EQ(row.at<double>({0, 0}), 2.0);
  EXPECT_DOUBLE_EQ(row.at<double>({1, 1}), 12.0);
  UniTensor d2 = cytnx::linalg::dot(left, vec2(1.0, 2.0));
  EXPECT_EQ(d2.rank(), 1u);
  UniTensor k = cytnx::linalg::kron(vec2(1.0, 2.0), vec2(3.0, 4.0));
  EXPECT_EQ(k.size(), 4u);
  UniTensor o = cytnx::linalg::outer(vec2(1.0, 2.0), vec2(3.0, 4.0));
  EXPECT_EQ(o.shape()[0], 2u);
  EXPECT_EQ(o.shape()[1], 2u);
  EXPECT_DOUBLE_EQ(o.at<double>({1, 1}), 8.0);
  UniTensor g = cytnx::linalg::gemm(1.0, left, left);
  EXPECT_DOUBLE_EQ(g.at<double>({0, 0}), 7.0);
  UniTensor cmat = mat22(1.0, 0.0, 0.0, 1.0);
  const void* before = cmat.storage();
  cytnx::linalg::gemm_(cytnx::Scalar(1.0), left, left, cytnx::Scalar(0.0), cmat);
  EXPECT_EQ(cmat.storage(), before);
  EXPECT_NEAR(cmat.at<double>({0, 0}), 7.0, 1e-12);
  UniTensor dv = cytnx::linalg::diag(vec2(2.0, 3.0));
  EXPECT_DOUBLE_EQ(dv.at<double>({1, 1}), 3.0);
  UniTensor vd = cytnx::linalg::vectordot(vec2(1.0, 2.0), vec2(1.0, 2.0));
  EXPECT_DOUBLE_EQ(vd.item(), 5.0);
}

TEST(FacadeLaterGroups, FactorizationDoors) {
  UniTensor m = mat22(1.0, 2.0, 3.0, 4.0);
  auto sv = cytnx::linalg::svd(m, true);
  ASSERT_EQ(sv.size(), 3u);
  EXPECT_EQ(sv[0].shape()[0], 2u);
  EXPECT_EQ(sv[1].shape()[0], 2u);
  EXPECT_EQ(sv[1].shape()[1], 2u);
  EXPECT_EQ(sv[2].shape()[0], 2u);
  EXPECT_EQ(sv[2].shape()[1], 2u);
  UniTensor recon;
  recon.init({2, 2}, Dtype::Float64, cytnx::k_device_cpu, true);
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      double acc = 0.0;
      for (int k = 0; k < 2; ++k) {
        acc += sv[1].at<double>({static_cast<std::uint64_t>(i), static_cast<std::uint64_t>(k)}) *
               sv[0].at<double>({static_cast<std::uint64_t>(k)}) *
               sv[2].at<double>({static_cast<std::uint64_t>(k), static_cast<std::uint64_t>(j)});
      }
      static_cast<double*>(recon.storage())[i * 2 + j] = acc;
    }
  }
  EXPECT_NEAR(recon.at<double>({0, 0}), 1.0, 1e-6);
  EXPECT_NEAR(recon.at<double>({1, 1}), 4.0, 1e-6);

  auto tr = cytnx::linalg::svd_truncate(m, 1, 0.0, true, 0, 1);
  EXPECT_EQ(tr[0].size(), 1u);

  UniTensor labeled;
  labeled.init({cytnx::Bond(4), cytnx::Bond(2), cytnx::Bond(2), cytnx::Bond(4)},
               {"d", "2", "3", "e"}, 2, Dtype::Float64, cytnx::k_device_cpu, false, "");
  labeled.fill(0.25);
  auto packed = cytnx::linalg::svd_truncate(labeled, 3);
  ASSERT_GE(packed.size(), 3u);
  EXPECT_TRUE(packed[0].is_diag());
  ASSERT_EQ(packed[0].bonds().size(), 2u);
  EXPECT_EQ(packed[0].bonds()[0].dim(), 3u);
  EXPECT_EQ(packed[0].bonds()[1].dim(), 3u);
  ASSERT_EQ(packed[1].bonds().size(), 3u);
  EXPECT_EQ(packed[1].bonds().back().dim(), 3u);
  ASSERT_EQ(packed[2].bonds().size(), 3u);
  EXPECT_EQ(packed[2].bonds().front().dim(), 3u);
  EXPECT_EQ(packed[1].bonds().back().dim(), packed[0].bonds()[0].dim());
  EXPECT_EQ(packed[2].bonds().front().dim(), packed[0].bonds()[0].dim());

  auto qrp = cytnx::linalg::qr(m, false);
  ASSERT_EQ(qrp.size(), 2u);
  EXPECT_EQ(qrp[1].shape()[0], 2u);
  UniTensor qrprod = cytnx::linalg::matmul(qrp[0], qrp[1]);
  EXPECT_NEAR(qrprod.at<double>({0, 0}), 1.0, 1e-6);
  EXPECT_NEAR(qrprod.at<double>({0, 1}), 2.0, 1e-6);
  EXPECT_NEAR(qrprod.at<double>({1, 0}), 3.0, 1e-6);
  EXPECT_NEAR(qrprod.at<double>({1, 1}), 4.0, 1e-6);

  UniTensor herm = mat22(2.0, 1.0, 1.0, 2.0);
  auto eh = cytnx::linalg::eigh(herm, true, false);
  ASSERT_EQ(eh.size(), 2u);
  EXPECT_EQ(eh[0].size(), 2u);
}

TEST(FacadeLaterGroups, ExpAndRelatedDoors) {
  UniTensor z = mat22(0.0, 0.0, 0.0, 0.0);
  UniTensor eh = cytnx::linalg::exp_h(z, 1.0, 0.0);
  EXPECT_NEAR(eh.at<double>({0, 0}), 1.0, 1e-8);
  EXPECT_NEAR(eh.at<double>({0, 1}), 0.0, 1e-8);
  EXPECT_NEAR(eh.at<double>({1, 1}), 1.0, 1e-8);
  UniTensor eye = mat22(1.0, 0.0, 0.0, 1.0);
  UniTensor rhs;
  rhs.init({2, 1}, Dtype::Float64);
  static_cast<double*>(rhs.storage())[0] = 3.0;
  static_cast<double*>(rhs.storage())[1] = 4.0;
  auto ls = cytnx::linalg::lstsq(eye, rhs);
  ASSERT_GE(ls.size(), 1u);
  EXPECT_NEAR(ls[0].at<double>({0, 0}), 3.0, 1e-6);
  EXPECT_NEAR(ls[0].at<double>({1, 0}), 4.0, 1e-6);
  UniTensor labeled;
  labeled.init_by_bonds({2, 2, 2});
  labeled.set_labels({"a", "b", "c"});
  labeled.set_rowrank_(1);
  auto hs = cytnx::linalg::hosvd(labeled, {1}, false, false);
  EXPECT_FALSE(hs.empty());
  UniTensor plain = mat22(1.0, 0.0, 0.0, 1.0);
  EXPECT_THROW(cytnx::linalg::hosvd(plain, {1}), error);
  UniTensor sub;
  sub.init({1}, Dtype::Float64);
  static_cast<double*>(sub.storage())[0] = 1.0;
  auto td = cytnx::linalg::tridiag(vec2(2.0, 3.0), sub, true, false);
  EXPECT_FALSE(td.empty());
}

class DiagOp : public LinOp {
 public:
  explicit DiagOp(std::uint64_t n) : LinOp("mv", n, Dtype::Float64, cytnx::k_device_cpu) {}
  UniTensor matvec(const UniTensor& in) override {
    UniTensor out = in.clone();
    if (out.rank() != 1) out.reshape_({static_cast<std::int64_t>(out.size())});
    auto* p = static_cast<double*>(out.storage());
    for (std::uint64_t i = 0; i < out.size(); ++i) p[i] *= static_cast<double>(i + 1);
    return out;
  }
};

TEST(FacadeLaterGroups, KrylovDoors) {
  DiagOp hop(3);
  UniTensor start;
  start.init({3}, Dtype::Float64);
  static_cast<double*>(start.storage())[0] = 1.0;
  static_cast<double*>(start.storage())[1] = 1.0;
  static_cast<double*>(start.storage())[2] = 1.0;
  auto gnd = cytnx::linalg::lanczos_gnd(&hop, 1.0e-14, true, start, false, 100000);
  ASSERT_FALSE(gnd.empty());
  EXPECT_NEAR(gnd[0].item(), 1.0, 1e-6);
  UniTensor bad;
  bad.init({2}, Dtype::Float64);
  EXPECT_THROW(cytnx::linalg::lanczos_gnd(&hop, 1.0e-14, true, bad), error);
  auto ar = cytnx::linalg::arnoldi(&hop, start, "LM", 10000, 0.0, 1, true, 0, false);
  EXPECT_FALSE(ar.empty());
  auto lc = cytnx::linalg::lanczos(&hop, start, "SA", 10000, 0.0, 1, true, false, false);
  EXPECT_FALSE(lc.empty());
  auto er = cytnx::linalg::lanczos_er(&hop, 1, true);
  EXPECT_FALSE(er.empty());
  auto ut = cytnx::linalg::lanczos_gnd_ut(&hop, start);
  EXPECT_NEAR(ut[0].item(), 1.0, 1e-6);
  UniTensor evolved = cytnx::linalg::lanczos_exp(&hop, start, 0.0);
  EXPECT_EQ(evolved.size(), 3u);
}
