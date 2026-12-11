#include "impl/presentation/facade_public_surface/facade_algo_arrange/facade_algo_arrange.hpp"
#include "impl/connectors/conn_presentation_modeling/protocol_adapt_forward/protocol_adapt_forward.hpp"
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include <cstring>

namespace cytnx {
namespace algo {

namespace {

UniTensor from_arrange(const conn_presentation_modeling::ArrangeWire& wire, std::uint64_t rank) {
  if (wire.code != ssot::ErrorCode::Ok) throw error("algo arrange rejected the request.");
  UniTensor out;
  if (rank <= 1) out.init({static_cast<std::uint64_t>(wire.data.size())}, ssot::Dtype::Float64);
  else out.init({wire.rows, wire.cols}, ssot::Dtype::Float64);
  if (!wire.data.empty()) {
    std::memcpy(out.storage(), wire.data.data(), wire.data.size() * sizeof(double));
  }
  return out;
}

void require_f64(const UniTensor& value) {
  if (value.dtype() != ssot::Dtype::Float64) {
    throw error("algo arrange is defined for Float64. Mixed dtype stays a named gap.");
  }
  if (!value.is_contiguous()) throw error("algo arrange requires a contiguous container.");
}

}  // namespace

UniTensor sort(const UniTensor& value) {
  require_f64(value);
  const auto shape = value.shape();
  return from_arrange(conn_presentation_modeling::adapt_forward_sort(
                          static_cast<const double*>(value.storage()), value.rank(), shape.data()),
                      value.rank());
}

UniTensor concatenate(const UniTensor& left, const UniTensor& right) {
  require_f64(left);
  require_f64(right);
  return from_arrange(conn_presentation_modeling::adapt_forward_concatenate(
                          static_cast<const double*>(left.storage()), left.rank(), left.size(),
                          static_cast<const double*>(right.storage()), right.rank(), right.size()),
                      1);
}

UniTensor vstack(const UniTensor& left, const UniTensor& right) {
  require_f64(left);
  require_f64(right);
  if (left.rank() != 2 || right.rank() != 2) throw error("vstack requires rank-2 inputs.");
  return from_arrange(conn_presentation_modeling::adapt_forward_vstack(
                          static_cast<const double*>(left.storage()), left.shape()[0], left.shape()[1],
                          static_cast<const double*>(right.storage()), right.shape()[0], right.shape()[1]),
                      2);
}

UniTensor hstack(const UniTensor& left, const UniTensor& right) {
  require_f64(left);
  require_f64(right);
  if (left.rank() != 2 || right.rank() != 2) throw error("hstack requires rank-2 inputs.");
  return from_arrange(conn_presentation_modeling::adapt_forward_hstack(
                          static_cast<const double*>(left.storage()), left.shape()[0], left.shape()[1],
                          static_cast<const double*>(right.storage()), right.shape()[0], right.shape()[1]),
                      2);
}

}  // namespace algo
}  // namespace cytnx
