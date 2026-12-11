#include <gtest/gtest.h>
#include <cstdint>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_label/facade_unitensor_label.hpp"

// Labels longer than 15 characters fault. That cap is a named gap against
// unbounded baseline labels. Modeling label match still reads the 15-character stub.
// Bond and Symmetry save/load stay named gaps until persistence exists.

using cytnx::Bond;
using cytnx::Symmetry;
using cytnx::UniTensor;
using cytnx::error;
using cytnx::fermionParity;
using cytnx::EVEN;
using cytnx::ODD;
using cytnx::ssot::BondDir;
using cytnx::ssot::Dtype;
using cytnx::ssot::SymmetryKind;

TEST(FacadeBondSpace, DimensionDirectionAndCloneIndependence) {
  Bond a(4, BondDir::Ket);
  EXPECT_EQ(a.dim(), 4u);
  EXPECT_EQ(a.dir(), BondDir::Ket);
  Bond b = a.clone();
  EXPECT_EQ(b.dim(), 4u);
  EXPECT_EQ(b.dir(), BondDir::Ket);
  Bond c = a.redirect();
  EXPECT_EQ(c.dir(), BondDir::Bra);
  EXPECT_EQ(a.dir(), BondDir::Ket);
}

TEST(FacadeBondSpace, LabelCapFaultsBeyondFifteen) {
  UniTensor t;
  t.init({2, 2}, Dtype::Float64);
  EXPECT_THROW(t.set_labels({"abcdefghijklmnop", "b"}), error);
  t.set_labels({"abcdefghijklmno", "b"});
  EXPECT_EQ(t.labels()[0], "abcdefghijklmno");
}

TEST(FacadeBondSpace, SymmetryDefaultFactoriesAndRules) {
  Symmetry def;
  EXPECT_EQ(def.kind(), SymmetryKind::U1);
  EXPECT_EQ(def.n(), 1);
  EXPECT_EQ(def.stype(), cytnx::U);
  EXPECT_EQ(def.stype_str(), "U1");
  EXPECT_TRUE(def == Symmetry::u1());

  EXPECT_TRUE(Symmetry(cytnx::U, 1) == Symmetry::u1());
  EXPECT_TRUE(Symmetry(cytnx::Z, 4) == Symmetry::zn(4));
  EXPECT_TRUE(Symmetry(cytnx::fPar, 0) == Symmetry::fermion_parity());
  EXPECT_TRUE(Symmetry(cytnx::fNum, 0) == Symmetry::fermion_number());
  EXPECT_THROW(Symmetry::zn(1), error);
  EXPECT_THROW(Symmetry::zn(0), error);
  EXPECT_THROW(Symmetry(cytnx::Void, 0), error);
  EXPECT_THROW(Symmetry(42, 0), error);

  Symmetry z5 = Symmetry::zn(5);
  Symmetry cloned = z5.clone();
  EXPECT_TRUE(cloned == z5);
  cloned.init(cytnx::U, 1);
  EXPECT_EQ(z5.stype_str(), "Z5");
  EXPECT_TRUE(cloned == Symmetry::u1());

  EXPECT_TRUE(Symmetry::zn(2) == Symmetry::zn(2));
  EXPECT_TRUE(Symmetry::zn(2) != Symmetry::zn(3));
  EXPECT_TRUE(Symmetry::u1() != Symmetry::zn(2));
  EXPECT_TRUE(Symmetry::fermion_parity() != Symmetry::fermion_number());

  EXPECT_TRUE(Symmetry::u1().check_qnum(-7));
  EXPECT_TRUE(Symmetry::u1().check_qnums({-1, 0, 99}));
  Symmetry z3 = Symmetry::zn(3);
  EXPECT_TRUE(z3.check_qnum(0));
  EXPECT_TRUE(z3.check_qnum(2));
  EXPECT_FALSE(z3.check_qnum(3));
  EXPECT_FALSE(z3.check_qnum(-1));
  EXPECT_TRUE(z3.check_qnums({0, 1, 2}));
  EXPECT_FALSE(z3.check_qnums({0, 3}));
  EXPECT_TRUE(z3.check_qnums({}));
  Symmetry fpar = Symmetry::fermion_parity();
  EXPECT_TRUE(fpar.check_qnum(0));
  EXPECT_TRUE(fpar.check_qnum(1));
  EXPECT_FALSE(fpar.check_qnum(2));
  EXPECT_FALSE(fpar.check_qnum(-1));
  EXPECT_TRUE(fpar.check_qnums({0, 1}));
  EXPECT_FALSE(fpar.check_qnums({2}));
  EXPECT_TRUE(fpar.check_qnums({}));
  EXPECT_TRUE(Symmetry::fermion_number().check_qnum(-5));

  Symmetry u1 = Symmetry::u1();
  EXPECT_EQ(u1.combine_rule(2, 3), 5);
  EXPECT_EQ(u1.combine_rule(2, 3, true), -5);
  EXPECT_EQ(u1.reverse_rule(-4), 4);
  EXPECT_EQ(z3.combine_rule(2, 2), 1);
  EXPECT_EQ(z3.combine_rule(1, 1, true), 1);
  EXPECT_EQ(z3.reverse_rule(2), 1);
  EXPECT_EQ(fpar.combine_rule(1, 1), 0);
  EXPECT_EQ(fpar.combine_rule(1, 0), 1);
  EXPECT_EQ(fpar.reverse_rule(1), 1);
  EXPECT_EQ(fpar.reverse_rule(0), 2);
  Symmetry fnum = Symmetry::fermion_number();
  EXPECT_EQ(fnum.combine_rule(2, -5), -3);
  EXPECT_EQ(fnum.reverse_rule(3), -3);

  EXPECT_EQ(u1.combine_rule(std::vector<std::int64_t>{0, 1}, std::vector<std::int64_t>{10, 20}),
            (std::vector<std::int64_t>{10, 20, 11, 21}));
  EXPECT_EQ(z3.combine_rule(std::vector<std::int64_t>{1, 2}, std::vector<std::int64_t>{2}),
            (std::vector<std::int64_t>{0, 1}));
  EXPECT_EQ(fpar.combine_rule(std::vector<std::int64_t>{0, 1}, std::vector<std::int64_t>{1}),
            (std::vector<std::int64_t>{1, 0}));
  EXPECT_EQ(fnum.combine_rule(std::vector<std::int64_t>{-1, 2}, std::vector<std::int64_t>{1}),
            (std::vector<std::int64_t>{0, 3}));

  Symmetry z4 = Symmetry::zn(4);
  std::int64_t out_scalar = -777;
  z4.combine_rule_(out_scalar, 3, 2);
  EXPECT_EQ(out_scalar, 1);
  z4.combine_rule_(out_scalar, 3, 2, true);
  EXPECT_EQ(out_scalar, 3);
  std::vector<std::int64_t> out_vec;
  z4.combine_rule_(out_vec, {0, 3}, {1, 2});
  EXPECT_EQ(out_vec, (std::vector<std::int64_t>{1, 2, 0, 1}));
  z4.reverse_rule_(out_scalar, 1);
  EXPECT_EQ(out_scalar, 3);

  EXPECT_THROW(z3.combine_rule(-1, 0), error);
  EXPECT_THROW(z3.reverse_rule(3), error);
  EXPECT_THROW(fpar.get_fermion_parity(5), error);
  EXPECT_EQ(u1.get_fermion_parity(3), EVEN);
  EXPECT_EQ(Symmetry::zn(2).get_fermion_parity(1), EVEN);
  EXPECT_EQ(fpar.get_fermion_parity(0), EVEN);
  EXPECT_EQ(fpar.get_fermion_parity(1), ODD);
  EXPECT_EQ(fnum.get_fermion_parity(4), EVEN);
  EXPECT_EQ(fnum.get_fermion_parity(-3), ODD);
  EXPECT_FALSE(u1.is_fermionic());
  EXPECT_TRUE(fpar.is_fermionic());
  EXPECT_EQ(fpar.n(), -2);
  EXPECT_EQ(fnum.n(), -1);
  EXPECT_EQ(fpar.stype_str(), "fP");
  EXPECT_EQ(fnum.stype_str(), "f#");
  u1.print_info();
  EXPECT_THROW(u1.save("sym"), error);
  EXPECT_THROW(Symmetry::load("sym"), error);
}

TEST(FacadeBondSpace, BondConstructionCombineAndIndependence) {
  Bond empty;
  EXPECT_EQ(empty.type(), BondDir::Regular);
  EXPECT_EQ(empty.dim(), 0u);

  Bond simple(5);
  EXPECT_EQ(simple.type(), BondDir::Regular);
  EXPECT_EQ(simple.dim(), 5u);
  EXPECT_EQ(simple.n_sym(), 0u);
  Bond redirected_reg = simple.redirect();
  EXPECT_EQ(redirected_reg.type(), BondDir::Regular);

  Bond ket(4, BondDir::Ket);
  Bond bra = ket.retype(BondDir::Bra);
  EXPECT_EQ(bra.type(), BondDir::Bra);
  EXPECT_EQ(ket.type(), BondDir::Ket);
  Bond back = bra.retype(BondDir::Ket);
  EXPECT_EQ(back.type(), BondDir::Ket);
  EXPECT_EQ(bra.type(), BondDir::Bra);
  Bond flipped = back.redirect();
  EXPECT_EQ(flipped.type(), BondDir::Bra);
  EXPECT_EQ(back.type(), BondDir::Ket);

  Bond bd1(3), bd2(2);
  Bond combined_dense = bd1.combine_bond(bd2);
  EXPECT_EQ(bd1.dim(), 3u);
  EXPECT_EQ(combined_dense.dim(), 6u);
  EXPECT_EQ(combined_dense.type(), BondDir::Regular);

  Bond bra1(3, BondDir::Bra), bra2(2, BondDir::Bra);
  Bond ket3(7, BondDir::Ket), bra4(5, BondDir::Bra);
  EXPECT_THROW(bra1.combine_bond(ket3), error);
  Bond bra5 = bra1.combine_bond(bra2);
  EXPECT_EQ(bra5.type(), BondDir::Bra);
  Bond all = bra1.combine_bonds({bra2, ket3.retype(BondDir::Bra), bra4.retype(BondDir::Bra)});
  EXPECT_EQ(all.dim(), 210u);

  Bond bd_sym_a(BondDir::Ket, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3});
  Bond bd_sym_b(BondDir::Bra, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3});
  std::vector<std::uint64_t> ind;
  EXPECT_EQ(bd_sym_a.dim(), 16u);
  EXPECT_EQ(bd_sym_a.n_sym(), 2u);
  EXPECT_EQ(bd_sym_a.syms(), std::vector<Symmetry>(2, Symmetry::u1()));
  EXPECT_EQ(bd_sym_a.type(), BondDir::Ket);
  EXPECT_EQ(bd_sym_a.qnums(),
            (std::vector<std::vector<std::int64_t>>{{0, 2}, {3, 5}, {1, 6}, {4, 1}}));
  EXPECT_EQ(bd_sym_a.syms_clone(), std::vector<Symmetry>(2, Symmetry::u1()));
  EXPECT_EQ(bd_sym_a.qnums_clone(),
            (std::vector<std::vector<std::int64_t>>{{0, 2}, {3, 5}, {1, 6}, {4, 1}}));
  EXPECT_EQ(&bd_sym_a.qnums(), &bd_sym_a.qnums());
  EXPECT_EQ(&bd_sym_a.syms(), &bd_sym_a.syms());
  EXPECT_EQ(&bd_sym_a.get_degeneracies(), &bd_sym_a.get_degeneracies());
  EXPECT_EQ(bd_sym_a.get_degeneracy({0, 2}, ind), 4u);
  EXPECT_EQ(ind, (std::vector<std::uint64_t>{0}));
  EXPECT_EQ(bd_sym_a.get_degeneracy({9, 9}, ind), 0u);
  EXPECT_TRUE(ind.empty());
  EXPECT_THROW(bd_sym_a.get_degeneracy({0, 2, 1}), error);
  bd_sym_a.get_unique_qnums(ind);
  EXPECT_EQ(ind, (std::vector<std::uint64_t>{4, 7, 2, 3}));
  EXPECT_EQ(bd_sym_a.get_degeneracies(), (std::vector<std::uint64_t>{4, 7, 2, 3}));

  EXPECT_EQ(bd_sym_b.dim(), 16u);
  EXPECT_EQ(bd_sym_b.type(), BondDir::Bra);

  Bond mixed(BondDir::Ket, {{0, 2}, {1, 5}, {1, 6}, {0, 1}}, {4, 7, 2, 3},
             {Symmetry::zn(2), Symmetry::u1()});
  EXPECT_EQ(mixed.syms(), (std::vector<Symmetry>{Symmetry::zn(2), Symmetry::u1()}));
  EXPECT_EQ(mixed.get_degeneracy({0, 2}), 4u);

  EXPECT_THROW(Bond(BondDir::Regular, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3}), error);
  EXPECT_THROW(Bond(BondDir::Ket, {{0, 2, 1}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3}), error);
  Bond zero_extent(BondDir::Ket, {{0, 2}}, {0}, {Symmetry::zn(2), Symmetry::u1()});
  EXPECT_EQ(zero_extent.dim(), 0u);
  EXPECT_EQ(zero_extent.get_degeneracy({0, 2}), 0u);
  EXPECT_THROW(Bond(BondDir::Ket, {{0, 2}, {3, 5}, {1, 6}}, {4, 7, 2, 3}), error);
  EXPECT_THROW(Bond(BondDir::Ket, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {}), error);
  EXPECT_THROW(Bond(BondDir::Ket, {}, {4, 7, 2, 3}), error);

  Bond pair_form(BondDir::Ket, {{{0, 2}, 4}, {{3, 5}, 7}}, {Symmetry::u1(), Symmetry::u1()});
  EXPECT_EQ(pair_form.dim(), 11u);

  Bond left(BondDir::Bra, {{0, 1}}, {3}, {Symmetry::u1(), Symmetry::zn(2)});
  Bond mid(BondDir::Bra, {{0, 0}, {2, 1}}, {1, 1}, {Symmetry::u1(), Symmetry::zn(2)});
  Bond right(BondDir::Bra, {{1, 1}}, {2}, {Symmetry::u1(), Symmetry::zn(2)});
  Bond grouped = left.combine_bond({mid, right});
  EXPECT_EQ(grouped.type(), BondDir::Bra);
  EXPECT_EQ(grouped, Bond(BondDir::Bra, {{1, 0}, {3, 1}}, {6, 6}, {Symmetry::u1(), Symmetry::zn(2)}));
  EXPECT_EQ(left.dim(), 3u);
  EXPECT_EQ(left.qnums(), (std::vector<std::vector<std::int64_t>>{{0, 1}}));

  Bond ket_sym(BondDir::Ket, {{1, 1}}, {2}, {Symmetry::u1(), Symmetry::zn(2)});
  Bond other_sym(BondDir::Bra, {{1, 1}}, {2}, {Symmetry::u1(), Symmetry::u1()});
  EXPECT_THROW(left.combine_bond(ket_sym), error);
  EXPECT_THROW(left.combine_bond(other_sym), error);

  Bond src(BondDir::Bra, {{0}, {3}}, {2, 3}, {Symmetry::u1()});
  Bond peer(BondDir::Bra, {{1}}, {4}, {Symmetry::u1()});
  Bond shared = src;
  Bond product = src.combine_bond(peer);
  EXPECT_EQ(product.dim(), src.dim() * peer.dim());
  EXPECT_EQ(src.dim(), 5u);
  EXPECT_EQ(src.qnums(), (std::vector<std::vector<std::int64_t>>{{0}, {3}}));
  EXPECT_EQ(shared.qnums(), src.qnums());
  Bond star = src * peer;
  EXPECT_EQ(star.dim(), product.dim());

  Bond assigned = src;
  assigned.set_type(BondDir::Ket);
  EXPECT_EQ(src.type(), BondDir::Bra);
  EXPECT_EQ(assigned.type(), BondDir::Ket);

  Bond dups(BondDir::Ket, {{1}, {0}, {1}}, {2, 3, 4}, {Symmetry::u1()});
  EXPECT_TRUE(dups.has_duplicate_qnums());
  std::vector<std::uint64_t> mapper;
  Bond grouped_dups = dups.group_duplicates(mapper);
  EXPECT_EQ(dups.qnums().size(), 3u);
  EXPECT_EQ(grouped_dups.qnums().size(), 2u);
  EXPECT_EQ(mapper.size(), 3u);

  Bond rev(BondDir::Ket, {{1}, {0}}, {1, 1}, {Symmetry::u1()});
  EXPECT_EQ(rev.calc_reverse_qnums(), (std::vector<std::vector<std::int64_t>>{{-1}, {0}}));
  EXPECT_EQ(rev.get_fermion_parity({1}), EVEN);

  Bond ferm(BondDir::Ket, {{0}, {1}}, {1, 1}, {Symmetry::fermion_parity()});
  EXPECT_EQ(ferm.get_fermion_parity({0}), EVEN);
  EXPECT_EQ(ferm.get_fermion_parity({1}), ODD);

  Bond qbond(BondDir::Ket, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3});
  EXPECT_THROW(qbond.retype(BondDir::Regular), error);
  EXPECT_THROW(qbond.clear_type(), error);
  EXPECT_EQ(qbond.type(), BondDir::Ket);
  Bond retyped = qbond.retype(BondDir::Bra);
  EXPECT_EQ(retyped.type(), BondDir::Bra);
  EXPECT_EQ(qbond.type(), BondDir::Ket);

  Bond inplace(3);
  inplace.combine_bond_(Bond(2));
  EXPECT_EQ(inplace.dim(), 6u);

  Bond init_target;
  init_target.init(BondDir::Ket, {{0, 2}, {3, 5}, {1, 6}, {4, 1}}, {4, 7, 2, 3});
  EXPECT_EQ(init_target.dim(), 16u);

  EXPECT_THROW(simple.get_unique_qnums(), error);
  EXPECT_THROW(bd_sym_a.save("bond"), error);
  EXPECT_THROW(Bond::load("bond"), error);

  Bond packed(12, BondDir::Regular, {Symmetry::u1()}, {{-1, 1, 1, -1, 2}, {3, 2, 1, 1, 5}});
  EXPECT_EQ(packed.dim(), 12u);
  EXPECT_TRUE(packed.get_degeneracies().empty());
  EXPECT_EQ(packed.qnums().size(), 2u);
}
