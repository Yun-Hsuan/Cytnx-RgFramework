#include "impl/presentation/facade_public_surface/facade_linalg_ops/facade_linalg_ops.hpp"
#include <complex>
#include <cstdint>
#include <set>
#include <vector>

namespace cytnx {
namespace linalg {

namespace {

double read_linear(const UniTensor& t, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(t.rank(), 0);
  std::uint64_t rest = linear;
  const auto shape = t.shape();
  if (t.rank() == 0) return t.item();
  for (std::int64_t i = static_cast<std::int64_t>(t.rank()) - 1; i >= 0; --i) {
    const std::uint64_t axis = static_cast<std::uint64_t>(i);
    const std::uint64_t dim = shape[axis] == 0 ? 1 : shape[axis];
    loc[axis] = rest % dim;
    rest /= dim;
  }
  const std::uint64_t index = t.storage_index(loc);
  if (t.dtype() == ssot::Dtype::Float64) return static_cast<const double*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Float32) return static_cast<const float*>(t.storage())[index];
  if (t.dtype() == ssot::Dtype::Int64) {
    return static_cast<double>(static_cast<const std::int64_t*>(t.storage())[index]);
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    return static_cast<double>(static_cast<const std::int32_t*>(t.storage())[index]);
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    return static_cast<const std::uint8_t*>(t.storage())[index] ? 1.0 : 0.0;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    return static_cast<const std::complex<double>*>(t.storage())[index].real();
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    return static_cast<const std::complex<float>*>(t.storage())[index].real();
  }
  throw error("product read dtype is unmapped.");
}

void write_linear(UniTensor& t, std::uint64_t linear, double value) {
  if (t.dtype() == ssot::Dtype::Float64) {
    static_cast<double*>(t.storage())[linear] = value;
    return;
  }
  if (t.dtype() == ssot::Dtype::Float32) {
    static_cast<float*>(t.storage())[linear] = static_cast<float>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int64) {
    static_cast<std::int64_t*>(t.storage())[linear] = static_cast<std::int64_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Int32) {
    static_cast<std::int32_t*>(t.storage())[linear] = static_cast<std::int32_t>(value);
    return;
  }
  if (t.dtype() == ssot::Dtype::Bool) {
    static_cast<std::uint8_t*>(t.storage())[linear] = value != 0.0 ? 1 : 0;
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(t.storage())[linear] = {value, 0.0};
    return;
  }
  if (t.dtype() == ssot::Dtype::Complex64) {
    static_cast<std::complex<float>*>(t.storage())[linear] = {static_cast<float>(value), 0.f};
    return;
  }
  throw error("product write dtype is unmapped.");
}

ssot::Dtype promote(ssot::Dtype left, ssot::Dtype right) {
  if (left == right) return left;
  auto rank_of = [](ssot::Dtype dtype) {
    if (dtype == ssot::Dtype::Complex128) return 1;
    if (dtype == ssot::Dtype::Complex64) return 2;
    if (dtype == ssot::Dtype::Float64) return 3;
    if (dtype == ssot::Dtype::Float32) return 4;
    if (dtype == ssot::Dtype::Int64) return 5;
    if (dtype == ssot::Dtype::Int32) return 6;
    return 7;
  };
  return rank_of(left) < rank_of(right) ? left : right;
}

std::vector<std::uint64_t> unravel(const std::vector<std::uint64_t>& shape, std::uint64_t linear) {
  std::vector<std::uint64_t> loc(shape.size(), 0);
  std::uint64_t rest = linear;
  for (std::int64_t i = static_cast<std::int64_t>(shape.size()) - 1; i >= 0; --i) {
    const std::uint64_t axis = static_cast<std::uint64_t>(i);
    const std::uint64_t dim = shape[axis] == 0 ? 1 : shape[axis];
    loc[axis] = rest % dim;
    rest /= dim;
  }
  return loc;
}

std::uint64_t ravel(const std::vector<std::uint64_t>& shape, const std::vector<std::uint64_t>& loc) {
  std::uint64_t index = 0;
  for (std::size_t i = 0; i < shape.size(); ++i) {
    index = index * (shape[i] == 0 ? 1 : shape[i]) + loc[i];
  }
  return index;
}

}  // namespace

UniTensor kron(const UniTensor& left, const UniTensor& right, bool lhs_pad_left,
               bool rhs_pad_left) {
  if (left.device() != right.device()) throw error("kron requires the same device.");
  if (left.is_void() || right.is_void()) throw error("kron rejects void input.");
  if (left.is_scalar() || right.is_scalar()) return left.mul(right);
  UniTensor a = left.is_contiguous() ? left : left.contiguous();
  UniTensor b = right.is_contiguous() ? right : right.contiguous();
  std::vector<std::uint64_t> ls = a.shape();
  std::vector<std::uint64_t> rs = b.shape();
  const std::size_t diff = ls.size() > rs.size() ? ls.size() - rs.size() : rs.size() - ls.size();
  std::vector<std::uint64_t> ones(diff, 1);
  if (ls.size() > rs.size()) {
    if (!rhs_pad_left) rs.insert(rs.end(), ones.begin(), ones.end());
    else {
      ones.insert(ones.end(), rs.begin(), rs.end());
      rs = ones;
    }
  } else if (ls.size() < rs.size()) {
    if (!lhs_pad_left) ls.insert(ls.end(), ones.begin(), ones.end());
    else {
      ones.insert(ones.end(), ls.begin(), ls.end());
      ls = ones;
    }
  }
  std::vector<std::uint64_t> out_shape(ls.size());
  for (std::size_t i = 0; i < ls.size(); ++i) out_shape[i] = ls[i] * rs[i];
  const ssot::Dtype out_dtype = promote(a.dtype(), b.dtype());
  UniTensor out;
  out.init(out_shape, out_dtype, a.device(), true);
  if (out.size() == 0) return out;
  UniTensor ac = a.dtype() == out_dtype ? a : a.astype(out_dtype);
  UniTensor bc = b.dtype() == out_dtype ? b : b.astype(out_dtype);
  std::vector<std::uint64_t> a_shape = ac.shape();
  std::vector<std::uint64_t> b_shape = bc.shape();
  if (a_shape.size() < ls.size()) {
    if (!lhs_pad_left) a_shape.insert(a_shape.end(), ls.size() - a_shape.size(), 1);
    else a_shape.insert(a_shape.begin(), ls.size() - a_shape.size(), 1);
  }
  if (b_shape.size() < rs.size()) {
    if (!rhs_pad_left) b_shape.insert(b_shape.end(), rs.size() - b_shape.size(), 1);
    else b_shape.insert(b_shape.begin(), rs.size() - b_shape.size(), 1);
  }
  for (std::uint64_t ia = 0; ia < ac.size(); ++ia) {
    const auto la = unravel(a_shape, ia);
    const double va = read_linear(ac, ia);
    for (std::uint64_t ib = 0; ib < bc.size(); ++ib) {
      const auto lb = unravel(b_shape, ib);
      std::vector<std::uint64_t> lo(out_shape.size(), 0);
      for (std::size_t d = 0; d < out_shape.size(); ++d) lo[d] = la[d] * rs[d] + lb[d];
      write_linear(out, ravel(out_shape, lo), va * read_linear(bc, ib));
    }
  }
  return out;
}

UniTensor matmul_dg(const UniTensor& left, const UniTensor& diagonal) {
  if (left.rank() > 2 || diagonal.rank() > 2) throw error("matmul_dg rejects rank greater than 2.");
  if (left.rank() == 0 || diagonal.rank() == 0) throw error("matmul_dg rejects rank 0.");
  if (left.rank() == diagonal.rank()) throw error("matmul_dg rejects equal ranks.");
  if (left.device() != diagonal.device()) throw error("matmul_dg requires the same device.");
  const ssot::Dtype out_dtype = promote(left.dtype(), diagonal.dtype());
  if (left.rank() == 2 && diagonal.rank() == 1) {
    if (left.shape()[1] != diagonal.size()) throw error("matmul_dg dimension mismatch.");
    UniTensor scaled;
    scaled.init(left.shape(), out_dtype, left.device(), true);
    UniTensor a = left.dtype() == out_dtype ? left : left.astype(out_dtype);
    UniTensor d = diagonal.dtype() == out_dtype ? diagonal : diagonal.astype(out_dtype);
    for (std::uint64_t r = 0; r < left.shape()[0]; ++r) {
      for (std::uint64_t c = 0; c < left.shape()[1]; ++c) {
        write_linear(scaled, r * left.shape()[1] + c,
                     read_linear(a, r * left.shape()[1] + c) * read_linear(d, c));
      }
    }
    return scaled;
  }
  if (left.rank() == 1 && diagonal.rank() == 2) {
    if (left.size() != diagonal.shape()[0]) throw error("matmul_dg dimension mismatch.");
    UniTensor scaled;
    scaled.init(diagonal.shape(), out_dtype, left.device(), true);
    UniTensor v = left.dtype() == out_dtype ? left : left.astype(out_dtype);
    UniTensor m = diagonal.dtype() == out_dtype ? diagonal : diagonal.astype(out_dtype);
    for (std::uint64_t r = 0; r < diagonal.shape()[0]; ++r) {
      for (std::uint64_t c = 0; c < diagonal.shape()[1]; ++c) {
        write_linear(scaled, r * diagonal.shape()[1] + c,
                     read_linear(v, r) * read_linear(m, r * diagonal.shape()[1] + c));
      }
    }
    return scaled;
  }
  throw error("matmul_dg rank pair is unmapped.");
}

UniTensor diag(const UniTensor& value) {
  if (value.is_void()) throw error("diag rejects void input.");
  if (value.rank() != 1 && value.rank() != 2) throw error("diag requires rank 1 or rank 2.");
  if (value.rank() == 2 && value.shape()[0] != value.shape()[1]) {
    throw error("diag requires a square matrix.");
  }
  UniTensor out;
  if (value.rank() == 1) out.init({value.shape()[0], value.shape()[0]}, value.dtype(), value.device(), true);
  else out.init({value.shape()[0]}, value.dtype(), value.device(), true);
  if (out.size() == 0) return out;
  if (value.rank() == 1) {
    for (std::uint64_t i = 0; i < value.shape()[0]; ++i) {
      write_linear(out, i * value.shape()[0] + i, read_linear(value, i));
    }
  } else {
    for (std::uint64_t i = 0; i < value.shape()[0]; ++i) {
      write_linear(out, i, read_linear(value, i * value.shape()[1] + i));
    }
  }
  return out;
}

UniTensor tensordot(const UniTensor& left, const UniTensor& right,
                    const std::vector<std::int64_t>& left_axes,
                    const std::vector<std::int64_t>& right_axes) {
  if (left_axes.size() != right_axes.size()) throw error("tensordot axes length mismatch.");
  auto norm_axis = [](std::int64_t axis, std::uint64_t rank) {
    if (axis < 0) axis += static_cast<std::int64_t>(rank);
    if (axis < 0 || static_cast<std::uint64_t>(axis) >= rank) throw error("tensordot axis out of range.");
    return static_cast<std::uint64_t>(axis);
  };
  std::vector<std::uint64_t> la;
  std::vector<std::uint64_t> ra;
  std::set<std::uint64_t> seen_l;
  std::set<std::uint64_t> seen_r;
  for (std::size_t i = 0; i < left_axes.size(); ++i) {
    const std::uint64_t a = norm_axis(left_axes[i], left.rank());
    const std::uint64_t b = norm_axis(right_axes[i], right.rank());
    if (!seen_l.insert(a).second || !seen_r.insert(b).second) throw error("tensordot duplicate axis.");
    if (left.shape()[a] != right.shape()[b]) throw error("tensordot contracted extents differ.");
    la.push_back(a);
    ra.push_back(b);
  }
  std::vector<std::uint64_t> out_shape;
  std::vector<std::uint64_t> keep_l;
  std::vector<std::uint64_t> keep_r;
  for (std::uint64_t i = 0; i < left.rank(); ++i) {
    if (seen_l.count(i)) continue;
    keep_l.push_back(i);
    out_shape.push_back(left.shape()[i]);
  }
  for (std::uint64_t i = 0; i < right.rank(); ++i) {
    if (seen_r.count(i)) continue;
    keep_r.push_back(i);
    out_shape.push_back(right.shape()[i]);
  }
  const ssot::Dtype out_dtype = promote(left.dtype(), right.dtype());
  UniTensor out;
  if (out_shape.empty()) out.init({}, out_dtype, left.device(), true);
  else out.init(out_shape, out_dtype, left.device(), true);
  UniTensor a = left.is_contiguous() ? left : left.contiguous();
  UniTensor b = right.is_contiguous() ? right : right.contiguous();
  if (a.dtype() != out_dtype) a = a.astype(out_dtype);
  if (b.dtype() != out_dtype) b = b.astype(out_dtype);
  std::uint64_t contract_n = 1;
  for (std::uint64_t axis : la) contract_n *= left.shape()[axis];
  const std::uint64_t n = out.size() == 0 ? 1 : out.size();
  for (std::uint64_t linear = 0; linear < (out_shape.empty() ? 1 : out.size()); ++linear) {
    const auto ol = out_shape.empty() ? std::vector<std::uint64_t>{} : unravel(out_shape, linear);
    double acc = 0.0;
    for (std::uint64_t c = 0; c < contract_n; ++c) {
      std::vector<std::uint64_t> cloc = la.empty() ? std::vector<std::uint64_t>{} : std::vector<std::uint64_t>(la.size(), 0);
      std::uint64_t rest = c;
      for (std::int64_t i = static_cast<std::int64_t>(la.size()) - 1; i >= 0; --i) {
        cloc[static_cast<std::size_t>(i)] = rest % left.shape()[la[static_cast<std::size_t>(i)]];
        rest /= left.shape()[la[static_cast<std::size_t>(i)]];
      }
      std::vector<std::uint64_t> lloc(left.rank(), 0);
      std::vector<std::uint64_t> rloc(right.rank(), 0);
      for (std::size_t i = 0; i < keep_l.size(); ++i) lloc[keep_l[i]] = ol.empty() ? 0 : ol[i];
      for (std::size_t i = 0; i < la.size(); ++i) {
        lloc[la[i]] = cloc[i];
        rloc[ra[i]] = cloc[i];
      }
      for (std::size_t i = 0; i < keep_r.size(); ++i) {
        rloc[keep_r[i]] = ol.empty() ? 0 : ol[keep_l.size() + i];
      }
      acc += read_linear(a, left.rank() == 0 ? 0 : ravel(left.shape(), lloc)) *
             read_linear(b, right.rank() == 0 ? 0 : ravel(right.shape(), rloc));
    }
    write_linear(out, out_shape.empty() ? 0 : linear, acc);
    (void)n;
  }
  return out;
}

UniTensor tensordot_dg(const UniTensor& left, const UniTensor& right,
                       const std::vector<std::int64_t>& left_axes,
                       const std::vector<std::int64_t>& right_axes) {
  UniTensor a = left.is_diag() ? left.to_dense() : left;
  UniTensor b = right.is_diag() ? right.to_dense() : right;
  return tensordot(a, b, left_axes, right_axes);
}

UniTensor outer(const UniTensor& left, const UniTensor& right) {
  if (left.rank() != 1 || right.rank() != 1) throw error("outer requires rank-1 inputs.");
  if (left.device() != right.device()) throw error("outer requires the same device.");
  UniTensor k = kron(left, right);
  k.reshape_({static_cast<std::int64_t>(left.size()), static_cast<std::int64_t>(right.size())});
  return k;
}

UniTensor directsum(const UniTensor& left, const UniTensor& right,
                    const std::vector<std::int64_t>& shared_axes) {
  if (left.rank() != right.rank()) throw error("directsum requires equal rank.");
  if (left.rank() == 0) throw error("directsum rejects rank-0 inputs.");
  if (left.device() != right.device()) throw error("directsum requires the same device.");
  std::set<std::uint64_t> shared;
  for (std::int64_t axis : shared_axes) {
    std::int64_t a = axis < 0 ? axis + static_cast<std::int64_t>(left.rank()) : axis;
    if (a < 0 || static_cast<std::uint64_t>(a) >= left.rank()) throw error("directsum axis out of range.");
    if (!shared.insert(static_cast<std::uint64_t>(a)).second) throw error("directsum duplicate axis.");
    if (left.shape()[static_cast<std::uint64_t>(a)] != right.shape()[static_cast<std::uint64_t>(a)]) {
      throw error("directsum shared extents differ.");
    }
  }
  std::vector<std::uint64_t> out_shape = left.shape();
  for (std::uint64_t i = 0; i < left.rank(); ++i) {
    if (!shared.count(i)) out_shape[i] = left.shape()[i] + right.shape()[i];
  }
  const ssot::Dtype out_dtype = promote(left.dtype(), right.dtype());
  UniTensor out;
  out.init(out_shape, out_dtype, left.device(), true);
  UniTensor a = left.dtype() == out_dtype ? left : left.astype(out_dtype);
  UniTensor b = right.dtype() == out_dtype ? right : right.astype(out_dtype);
  for (std::uint64_t i = 0; i < a.size(); ++i) {
    auto loc = unravel(a.shape(), i);
    write_linear(out, ravel(out_shape, loc), read_linear(a, i));
  }
  for (std::uint64_t i = 0; i < b.size(); ++i) {
    auto loc = unravel(b.shape(), i);
    for (std::uint64_t d = 0; d < loc.size(); ++d) {
      if (!shared.count(d)) loc[d] += left.shape()[d];
    }
    write_linear(out, ravel(out_shape, loc), read_linear(b, i));
  }
  return out;
}

UniTensor vectordot(const UniTensor& left, const UniTensor& right, bool is_conj) {
  if (left.rank() != 1 || right.rank() != 1) throw error("vectordot requires rank-1 inputs.");
  if (left.size() != right.size()) throw error("vectordot requires equal lengths.");
  if (left.device() != right.device()) throw error("vectordot requires the same device.");
  const ssot::Dtype out_dtype = promote(left.dtype(), right.dtype());
  UniTensor out;
  out.init({}, out_dtype, left.device(), true);
  UniTensor a = left.dtype() == out_dtype ? left : left.astype(out_dtype);
  UniTensor b = right.dtype() == out_dtype ? right : right.astype(out_dtype);
  double sum = 0.0;
  double sum_im = 0.0;
  for (std::uint64_t i = 0; i < a.size(); ++i) {
    if (a.dtype() == ssot::Dtype::Complex128) {
      auto lv = static_cast<const std::complex<double>*>(a.storage())[i];
      auto rv = static_cast<const std::complex<double>*>(b.storage())[i];
      if (is_conj) lv = std::conj(lv);
      const auto prod = lv * rv;
      sum += prod.real();
      sum_im += prod.imag();
    } else {
      double lv = read_linear(a, i);
      if (is_conj) lv = lv;
      sum += lv * read_linear(b, i);
    }
  }
  if (out.dtype() == ssot::Dtype::Complex128) {
    static_cast<std::complex<double>*>(out.storage())[0] = {sum, sum_im};
  } else {
    write_linear(out, 0, sum);
  }
  return out;
}

UniTensor dot(const UniTensor& left, const UniTensor& right) {
  if (left.is_void() || right.is_void()) throw error("dot rejects void input.");
  if (left.device() != right.device()) throw error("dot requires the same device.");
  if (left.rank() == 1 && right.rank() == 1) return vectordot(left, right, false);
  if (left.rank() == 2 && right.rank() == 2) return matmul(left, right);
  if (left.rank() >= 2 && right.rank() == 1) {
    if (left.shape().back() != right.shape()[0]) throw error("dot dimension mismatch.");
    const ssot::Dtype out_dtype = promote(left.dtype(), right.dtype());
    std::vector<std::uint64_t> newshape = left.shape();
    newshape.pop_back();
    UniTensor out;
    out.init(newshape, out_dtype, left.device(), true);
    if (right.shape()[0] == 0 || out.is_empty()) return out;
    UniTensor a = left.is_contiguous() ? left : left.contiguous();
    UniTensor b = right.is_contiguous() ? right : right.contiguous();
    if (a.dtype() != out_dtype) a = a.astype(out_dtype);
    if (b.dtype() != out_dtype) b = b.astype(out_dtype);
    const std::uint64_t inner = right.shape()[0];
    const std::uint64_t rows = out.size();
    for (std::uint64_t r = 0; r < rows; ++r) {
      double acc = 0.0;
      for (std::uint64_t k = 0; k < inner; ++k) acc += read_linear(a, r * inner + k) * read_linear(b, k);
      write_linear(out, r, acc);
    }
    return out;
  }
  throw error("dot rank pair is unmapped.");
}

UniTensor ger(const UniTensor& x, const UniTensor& y, const Scalar& scale) {
  if (x.rank() != 1 || y.rank() != 1) throw error("ger requires rank-1 inputs.");
  if (x.device() != y.device()) throw error("ger requires the same device.");
  ssot::Dtype out_dtype = promote(x.dtype(), y.dtype());
  if (out_dtype == ssot::Dtype::Bool || out_dtype == ssot::Dtype::Int32 ||
      out_dtype == ssot::Dtype::Int64) {
    out_dtype = ssot::Dtype::Float64;
  }
  UniTensor out;
  out.init({x.size(), y.size()}, out_dtype, x.device(), true);
  UniTensor a = x.dtype() == out_dtype ? x : x.astype(out_dtype);
  UniTensor b = y.dtype() == out_dtype ? y : y.astype(out_dtype);
  for (std::uint64_t i = 0; i < x.size(); ++i) {
    for (std::uint64_t j = 0; j < y.size(); ++j) {
      write_linear(out, i * y.size() + j, scale.real() * read_linear(a, i) * read_linear(b, j));
    }
  }
  return out;
}

}  // namespace linalg
}  // namespace cytnx
