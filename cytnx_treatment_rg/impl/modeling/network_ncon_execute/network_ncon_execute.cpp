#include "impl/modeling/network_ncon_execute/network_ncon_execute.hpp"
#include "impl/modeling/unitensor_pair_contract/unitensor_pair_contract.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace cytnx {
namespace modeling {
namespace network_ncon_execute {
namespace {

struct Live {
  ssot::TensorMeta meta;
  std::vector<double> data;
  int labels[8];
  std::uint64_t origin;
};

void write_label(char dst[16], int label) {
  std::snprintf(dst, 16, "%d", label);
  dst[15] = '\0';
}

std::uint64_t product(const std::uint64_t* shape, std::uint64_t rank) {
  std::uint64_t n = 1;
  for (std::uint64_t i = 0; i < rank; ++i) n *= shape[i];
  return n;
}

bool has_label(const Live& t, int label) {
  for (std::uint64_t i = 0; i < t.meta.n_bonds; ++i) {
    if (t.labels[i] == label) return true;
  }
  return false;
}

Live from_in(const NconIn& in, std::uint64_t origin) {
  Live t;
  t.meta = ssot::TensorMeta{};
  t.meta.dtype = ssot::Dtype::Float64;
  t.meta.is_diag = false;
  t.meta.is_braket_form = false;
  t.meta.n_bonds = in.rank;
  t.meta.n_labels = in.rank;
  t.meta.rowrank = in.rank;
  for (std::uint64_t i = 0; i < in.rank; ++i) {
    t.meta.bonds[i] = {ssot::BondDir::Regular, ssot::SymmetryKind::None,
                       in.shape[i], false};
    t.labels[i] = in.labels[i];
    write_label(t.meta.label_stubs[i], in.labels[i]);
  }
  t.data.assign(in.data, in.data + in.n);
  t.origin = origin;
  return t;
}

}  // namespace

NconOut ncon_dense_f64(const NconIn* tensors, std::uint64_t n_tensors,
                      const int* cont_order, std::uint64_t n_order,
                      bool optimize, bool check_network) {
  NconOut out{};
  out.code = ssot::ErrorCode::Invalid;
  out.rank = 0;
  if (optimize) {
    out.code = ssot::ErrorCode::Internal;
    return out;
  }
  if (check_network) return out;
  if (tensors == nullptr || n_tensors < 2) return out;

  std::vector<Live> live;
  live.reserve(static_cast<std::size_t>(n_tensors));
  std::vector<int> positives;
  for (std::uint64_t t = 0; t < n_tensors; ++t) {
    if (tensors[t].data == nullptr || tensors[t].rank == 0 ||
        tensors[t].rank > 8) {
      return out;
    }
    const std::uint64_t need = product(tensors[t].shape, tensors[t].rank);
    if (need != tensors[t].n) {
      out.code = ssot::ErrorCode::Extent;
      return out;
    }
    live.push_back(from_in(tensors[t], t));
    for (std::uint64_t a = 0; a < tensors[t].rank; ++a) {
      if (tensors[t].labels[a] > 0) positives.push_back(tensors[t].labels[a]);
    }
  }

  std::vector<int> order;
  if (n_order == 0) {
    std::sort(positives.begin(), positives.end());
    positives.erase(std::unique(positives.begin(), positives.end()),
                    positives.end());
    order = positives;
  } else {
    if (cont_order == nullptr) return out;
    order.assign(cont_order, cont_order + n_order);
  }

  for (int label : order) {
    int ia = -1;
    int ib = -1;
    for (std::uint64_t i = 0; i < live.size(); ++i) {
      if (!has_label(live[i], label)) continue;
      if (ia < 0) {
        ia = static_cast<int>(i);
      } else if (ib < 0) {
        ib = static_cast<int>(i);
      } else {
        return out;
      }
    }
    if (ia < 0 || ib < 0) return out;
    if (live[static_cast<std::size_t>(ib)].origin <
        live[static_cast<std::size_t>(ia)].origin) {
      const int tmp = ia;
      ia = ib;
      ib = tmp;
    }
    Live& A = live[static_cast<std::size_t>(ia)];
    Live& B = live[static_cast<std::size_t>(ib)];
    const auto contracted = unitensor_pair_contract::contract_pair_owned(
        A.meta, A.data.data(),
        static_cast<std::uint64_t>(A.data.size() * sizeof(double)), B.meta,
        B.data.data(),
        static_cast<std::uint64_t>(B.data.size() * sizeof(double)));
    if (contracted.code != ssot::ErrorCode::Ok ||
        contracted.view.buffer.data == nullptr) {
      out.code = contracted.code != ssot::ErrorCode::Ok ? contracted.code
                                                       : ssot::ErrorCode::Internal;
      return out;
    }
    Live next;
    next.meta = contracted.meta;
    const std::uint64_t nbytes = contracted.view.buffer.nbytes;
    if (nbytes % sizeof(double) != 0) return out;
    const std::uint64_t ne = nbytes / sizeof(double);
    const double* src = static_cast<const double*>(contracted.view.buffer.data);
    next.data.assign(src, src + ne);
    for (std::uint64_t i = 0; i < next.meta.n_bonds; ++i) {
      int lab = 0;
      std::sscanf(next.meta.label_stubs[i], "%d", &lab);
      next.labels[i] = lab;
    }
    next.origin = A.origin;
    const int hi = ia > ib ? ia : ib;
    const int lo = ia > ib ? ib : ia;
    live.erase(live.begin() + hi);
    live.erase(live.begin() + lo);
    live.push_back(std::move(next));
  }

  if (live.size() != 1) return out;
  out.code = ssot::ErrorCode::Ok;
  out.data = std::move(live[0].data);
  out.rank = live[0].meta.n_bonds;
  for (std::uint64_t i = 0; i < out.rank; ++i) {
    out.shape[i] = live[0].meta.bonds[i].dim;
    out.labels[i] = live[0].labels[i];
  }
  return out;
}

}  // namespace network_ncon_execute
}  // namespace modeling
}  // namespace cytnx
