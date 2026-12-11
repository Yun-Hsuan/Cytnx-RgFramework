#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>

namespace cytnx {

Accessor::Accessor() = default;

Accessor Accessor::all() { return Accessor(); }

Accessor Accessor::range(std::int64_t begin, std::int64_t end) {
  Accessor out;
  out.spec_ = {begin, end};
  return out;
}

Accessor Accessor::index(std::int64_t value) {
  Accessor out;
  out.spec_ = {value};
  return out;
}

const std::vector<std::int64_t>& Accessor::spec() const { return spec_; }

Scalar::Scalar() : real_(0.0), imag_(0.0) {}

Scalar::Scalar(double value) : real_(value), imag_(0.0) {}

Scalar::Scalar(double real, double imag) : real_(real), imag_(imag) {}

double Scalar::real() const { return real_; }

double Scalar::imag() const { return imag_; }

Scalar::operator double() const { return real_; }

}  // namespace cytnx
