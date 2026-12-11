#pragma once
#include <cstdint>
#include <memory>
#include "impl/ssot/schema_error_define/schema_error_define.hpp"
#include "impl/ssot/schema_handle_define/schema_handle_define.hpp"
#include "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"

namespace cytnx {
namespace modeling {
namespace unitensor_block_operate {

// Local diag sector label. Extent lives on each sector RankNLayout.
inline constexpr std::uint64_t k_block_sector_cap = 8;

struct BlockDiagSector {
  std::int64_t u1_qnum;
  std::uint64_t deg;
};

struct BlockOwnedResult {
  ssot::ErrorCode code;
  ssot::TensorMeta meta;
  std::uint64_t n_sectors;
  BlockDiagSector sectors[k_block_sector_cap];
  ssot::SymmetryKind sym_kind;
  ssot::DenseBufferView view;
  std::shared_ptr<void> keep_alive;
};

BlockOwnedResult init_diag_u1_owned(const BlockDiagSector* sectors,
                                    std::uint64_t n_sectors,
                                    const char label0[16],
                                    const char label1[16]);

BlockOwnedResult put_sector_fill_owned(const BlockOwnedResult& in,
                                       std::uint64_t bkidx, double fill);

BlockOwnedResult get_sector_view(const BlockOwnedResult& in, std::uint64_t bkidx,
                                 const double** data, std::uint64_t* len);

// F2 narrow: complementary labels full-leg diag contract; LOCAL_EPHEMERAL.
BlockOwnedResult contract_diag_full_owned(const BlockOwnedResult& left,
                                          const BlockOwnedResult& right);

BlockOwnedResult permute_diag_owned(const BlockOwnedResult& in,
                                   const std::uint64_t* axes,
                                   std::uint64_t n_axes);

// Elementwise on the stored diag shell. A qnum layout this shell cannot
// express returns Invalid. Multi-block U1 Add of mismatched sectors stays a gap.
BlockOwnedResult add_diag_owned(const BlockOwnedResult& left,
                                const BlockOwnedResult& right);
BlockOwnedResult sub_diag_owned(const BlockOwnedResult& left,
                                const BlockOwnedResult& right);
// Rank-2 Float64: swap the two bonds and copy values. Dagger does not conjugate.
BlockOwnedResult transpose_diag_owned(const BlockOwnedResult& in);
BlockOwnedResult dagger_diag_owned(const BlockOwnedResult& in);

BlockOwnedResult group_basis_diag_owned(const BlockOwnedResult& in);

BlockOwnedResult combine_bonds_diag_owned(const BlockOwnedResult& in,
                                         const std::uint64_t* axes,
                                         std::uint64_t n_axes);

BlockOwnedResult trace_diag_owned(const BlockOwnedResult& in);

struct ElemExistsResult {
  ssot::ErrorCode code;
  bool exists;
};
ElemExistsResult elem_exists_diag(const BlockOwnedResult& in,
                                  std::uint64_t row,
                                  std::uint64_t col);

BlockOwnedResult truncate_diag_owned(const BlockOwnedResult& in,
                                    std::uint64_t keep_dim);

}  // namespace unitensor_block_operate
}  // namespace modeling
}  // namespace cytnx
