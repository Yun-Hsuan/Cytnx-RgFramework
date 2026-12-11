#include "impl/presentation/facade_public_surface/facade_unitensor_contract/facade_unitensor_contract.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include <cstring>
#include <vector>

namespace cytnx {

namespace {

void require_contract_pair(const UniTensor& left, const UniTensor& right) {
  if (left.uten_type() != right.uten_type()) throw error("contract kind mismatch faults.");
  if (left.is_tag() && right.is_tag()) {
    const auto lb = left.bonds();
    const auto rb = right.bonds();
    bool matched = false;
    for (const Bond& a : lb) {
      for (const Bond& b : rb) {
        if ((a.dir() == ssot::BondDir::Bra && b.dir() == ssot::BondDir::Ket) ||
            (a.dir() == ssot::BondDir::Ket && b.dir() == ssot::BondDir::Bra)) {
          matched = true;
        }
      }
    }
    if (!matched) throw error("tagged contraction requires bra against ket.");
  }
}

UniTensor adopt_contract(const conn_presentation_modeling::ContractWire& wire, int device) {
  if (wire.code != ssot::ErrorCode::Ok) throw error("contract rejected the request.");
  UniTensor out;
  std::vector<std::uint64_t> shape;
  for (std::uint64_t i = 0; i < wire.meta.n_bonds; ++i) shape.push_back(wire.meta.bonds[i].dim);
  if (wire.meta.n_bonds == 0) {
    out.init({}, ssot::Dtype::Float64, device, true);
    if (wire.data != nullptr) {
      static_cast<double*>(out.storage())[0] = static_cast<const double*>(wire.data)[0];
    }
    return out;
  }
  out.init(shape, ssot::Dtype::Float64, device, true);
  if (wire.data != nullptr && wire.nbytes > 0 && out.storage() != nullptr) {
    const std::uint64_t n = wire.nbytes < out.nbytes() ? wire.nbytes : out.nbytes();
    std::memcpy(out.storage(), wire.data, static_cast<std::size_t>(n));
  } else if (wire.data != nullptr && out.storage() != nullptr) {
    std::memcpy(out.storage(), wire.data, static_cast<std::size_t>(out.nbytes()));
  }
  std::vector<std::string> labels;
  for (std::uint64_t i = 0; i < wire.meta.n_labels; ++i) labels.emplace_back(wire.meta.label_stubs[i]);
  if (!labels.empty() && labels.size() == out.rank()) out.set_labels(labels);
  return out;
}

conn_presentation_modeling::BlockPack pack_diag(const UniTensor& t) {
  conn_presentation_modeling::BlockPack pack;
  pack.meta = t.meta();
  pack.labels = t.labels();
  const auto qnums = t.get_blocks_qnums();
  const auto blocks = t.get_blocks();
  for (std::size_t i = 0; i < qnums.size(); ++i) {
    pack.qnums.push_back(qnums[i].empty() ? 0 : qnums[i][0]);
    pack.degs.push_back(blocks[i].size() == 0 ? 1 : blocks[i].size());
    if (blocks[i].dtype() == ssot::Dtype::Float64 && blocks[i].storage() != nullptr) {
      pack.fills.push_back(static_cast<const double*>(blocks[i].storage())[0]);
    } else {
      pack.fills.push_back(0.0);
    }
  }
  return pack;
}

conn_presentation_modeling::FermionPack pack_fermion_dense(const UniTensor& t) {
  conn_presentation_modeling::FermionPack pack;
  pack.meta = t.meta();
  pack.labels = t.labels();
  if (t.rank() != 3 || t.dtype() != ssot::Dtype::Float64) return pack;
  const auto shape = t.shape();
  if (shape[0] == 4 && pack.labels.size() == 3) {
    pack.labels = {t.labels()[2], t.labels()[1], t.labels()[0]};
  }
  const auto* data = static_cast<const double*>(t.storage());
  const bool dual = shape[0] == 4;
  for (std::uint64_t i = 0; i < shape[0]; ++i) {
    for (std::uint64_t j = 0; j < shape[1]; ++j) {
      for (std::uint64_t k = 0; k < shape[2]; ++k) {
        const double v = data[t.storage_index({i, j, k})];
        if (v == 0.0) continue;
        if (dual) {
          pack.i.push_back(k);
          pack.j.push_back(j);
          pack.k.push_back(i);
        } else {
          pack.i.push_back(i);
          pack.j.push_back(j);
          pack.k.push_back(k);
        }
        pack.values.push_back(v);
      }
    }
  }
  return pack;
}

}  // namespace

UniTensor UniTensor::contract(const UniTensor& rhs) const {
  require_init();
  rhs.require_init();
  require_contract_pair(*this, rhs);
  using KindFn = UniTensor (*)(const UniTensor&, const UniTensor&);
  if (uten_type() == 0) {
    UniTensor left = is_contiguous() ? *this : contiguous();
    UniTensor right = rhs.is_contiguous() ? rhs : rhs.contiguous();
    const auto wire = conn_presentation_modeling::adapt_forward_contract_pair(
        left.meta(), left.storage(), left.nbytes(), right.meta(), right.storage(), right.nbytes());
    return adopt_contract(wire, device());
  }
  if (uten_type() == 2) {
    const auto wire = conn_presentation_modeling::adapt_forward_contract_diag(pack_diag(*this),
                                                                            pack_diag(rhs));
    UniTensor out = adopt_contract(wire, device());
    return out;
  }
  if (uten_type() == 3) {
    const auto wire = conn_presentation_modeling::adapt_forward_contract_fermion(
        pack_fermion_dense(*this), pack_fermion_dense(rhs));
    return adopt_contract(wire, device());
  }
  throw error("unmapped kind.");
}

}  // namespace cytnx
