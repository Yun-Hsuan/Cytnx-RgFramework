[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_unitensor_shell.hpp"
role = "ADAPTER"
site_id = "facade_unitensor_shell"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "unitensor"
action = "shell"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_state.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Container state shared by shell methods."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_shell_to_bond"
reason = "Public Bond Symmetry Accessor and Scalar types."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "RankNLayout geometry."

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "TensorMeta labeled shell state."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Dtype."

[[allowed_imports]]
target = "impl/ssot/schema_device_define/schema_device_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Device."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Buffer handle and lease view."

[[allowed_imports]]
target = "impl/ssot/schema_error_define/schema_error_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "ErrorCode status channel."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "shape and stride sequences."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "dtype_str and device_str."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "shared buffer ownership."

[[allowed_imports]]
target = "<stdexcept>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "cytnx::error derives std::logic_error."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<initializer_list>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."


[[allowed_imports]]
target = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Allocate owned ArenaLease bytes; never import impl/memory_layout."

[[interfaces]]
symbol = "cytnx::UniTensor::init"
inputs = ["shape", "dtype", "device", "init_zero"]
outputs = ["void"]
intent = "Allocate RankNLayout and buffer for the public container."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::from_storage"
inputs = ["data", "nbytes", "dtype"]
outputs = ["UniTensor"]
intent = "Wrap an existing byte buffer as a rank-1 container."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::clone"
inputs = []
outputs = ["UniTensor"]
intent = "Deep copy of layout metadata and bytes."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::shape"
inputs = []
outputs = ["shape"]
intent = "Logical extents from RankNLayout."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::same_data"
inputs = ["rhs"]
outputs = ["bool"]
intent = "True when both containers share the same buffer identity."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::equiv_shape"
inputs = ["rhs"]
outputs = ["bool"]
intent = "True when both containers have the same shape."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::storage"
inputs = []
outputs = ["buffer"]
intent = "Shared buffer view."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::init_by_tensor"
inputs = ["src", "is_diag", "rowrank", "labels"]
outputs = ["void"]
intent = "Share the source buffer and attach labels."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::uten_type"
inputs = []
outputs = ["int"]
intent = "Void Dense Sparse Block or BlockFermionic code."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::n_blocks"
inputs = []
outputs = ["uint64"]
intent = "Dense returns 1. Block form returns the stored block count."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::flattened_dimension"
inputs = []
outputs = ["uint64"]
intent = "Vector-space dimension of the bonds."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::name"
inputs = []
outputs = ["string"]
intent = "Stored container name."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::syms"
inputs = []
outputs = ["Symmetry"]
intent = "Symmetry values of the bonds."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::bonds"
inputs = []
outputs = ["Bond"]
intent = "Stored public bonds."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::bond_"
inputs = ["index"]
outputs = ["Bond"]
intent = "Shared bond reference by index or label."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::bond"
inputs = ["index"]
outputs = ["Bond"]
intent = "Clone of one stored bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dtype"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method dtype used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::device"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method device used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dtype_str"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method dtype_str used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::device_str"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method device_str used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::strides"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method strides used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::rank"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method rank used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::size"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method size used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_void"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_void used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_scalar"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_scalar used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_empty"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_empty used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_contiguous"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_contiguous used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_diag"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_diag used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_tag"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_tag used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_braket_form"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_braket_form used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::is_blockform"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method is_blockform used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::uten_type_str"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method uten_type_str used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_index"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_index used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::signflip"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method signflip used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::layout"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method layout used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::meta"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method meta used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::nbytes"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method nbytes used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::storage_index"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method storage_index used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::reorder_by_labels"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method reorder_by_labels used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::adopt_view"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method adopt_view used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sync_meta"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method sync_meta used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method permute_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method permute used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::contiguous"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method contiguous used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::contiguous_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method contiguous_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::reshape_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method reshape_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::reshape"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method reshape used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::flatten"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method flatten used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::flatten_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method flatten_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_dense"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method to_dense used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_dense_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method to_dense_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bond_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method combine_bond_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bond"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method combine_bond used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::combine_bonds"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method combine_bonds used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::truncate_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method truncate_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::truncate"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method truncate used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::group_basis_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method group_basis_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::group_basis"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method group_basis used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute_nosignflip_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method permute_nosignflip_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::permute_nosignflip"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method permute_nosignflip used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::twist_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method twist_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::twist"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method twist used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::fermion_twists_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method fermion_twists_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::fermion_twists"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method fermion_twists used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::apply"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method apply used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::apply_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method apply_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::add"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method add used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::add_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method add_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sub"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method sub used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sub_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method sub_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::mul"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method mul used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::mul_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method mul_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::div"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method div used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::div_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method div_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::cpr"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method cpr used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::mod"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method mod used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::append"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method append used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::conj"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method conj used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::conj_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method conj_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::trace"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method trace used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::trace_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method trace_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::norm"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method norm used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::norm_tensor"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method norm_tensor used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::abs"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method abs used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::abs_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method abs_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::exp"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method exp used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::exp_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method exp_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::pow"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method pow used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::pow_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method pow_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method inv used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method inv_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::transpose"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method transpose used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::transpose_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method transpose_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dagger"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method dagger used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::dagger_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method dagger_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::normalize"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method normalize used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::normalize_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method normalize_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::contract"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method contract used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::max"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method max used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::min"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method min used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::svd"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method svd used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::eigh"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method eigh used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_m"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method inv_m used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::inv_m_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method inv_m_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::det"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method det used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_block"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_block used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_block_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_block_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_blocks"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_blocks used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_blocks_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_blocks_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::put_block"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method put_block used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::put_block_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method put_block_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_blocks_qnums"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_blocks_qnums used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_total_qnums"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_total_qnums used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_qindices"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_qindices used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get_itoi"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get_itoi used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::elem_exists"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method elem_exists used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::labels"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method labels used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_labels"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_labels used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_label_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_label_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_label"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_label used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabel_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method relabel_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabels_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method relabels_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabel"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method relabel used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::relabels"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method relabels used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_name_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_name_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::rowrank"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method rowrank used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_rowrank_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_rowrank_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_rowrank"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set_rowrank used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::tag_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method tag_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::init_by_bonds"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method init_by_bonds used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::save"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method save used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_file"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method to_file used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::load"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method load used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::from_file"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method from_file used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::save_stream"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method save_stream used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::load_stream"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method load_stream used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::gpu_ptr"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method gpu_ptr used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::gpu_ptr_as"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method gpu_ptr_as used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_diagram"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method print_diagram used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_blocks"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method print_blocks used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::print_block"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method print_block used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::convert_from_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method convert_from_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::convert_from"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method convert_from used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::astype"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method astype used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method to used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::to_"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method to_ used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::real"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method real used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::imag"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method imag used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::item"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method item used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::fill"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method fill used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::get"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method get used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method set used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::ptr"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method ptr used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::zeros"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method zeros used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::ones"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method ones used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::identity"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method identity used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::eye"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method eye used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::arange"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method arange used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::linspace"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method linspace used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::normal"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method normal used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::uniform"
inputs = []
outputs = ["value"]
intent = "Public UniTensor method uniform used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator+"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator-"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator*"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator/"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator+="
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator-="
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator*="
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator/="
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator()"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator[]"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::operator="
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor"
inputs = []
outputs = ["value"]
intent = "Public UniTensor constructor or operator used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::state_clone"
inputs = []
outputs = ["value"]
intent = "Public accessor state_clone used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::layout_mut"
inputs = []
outputs = ["value"]
intent = "Public accessor layout_mut used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::labels_mut"
inputs = []
outputs = ["value"]
intent = "Public accessor labels_mut used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::labels_view"
inputs = []
outputs = ["value"]
intent = "Public accessor labels_view used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::bonds_mut"
inputs = []
outputs = ["value"]
intent = "Public accessor bonds_mut used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::bonds_view"
inputs = []
outputs = ["value"]
intent = "Public accessor bonds_view used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_buffer"
inputs = []
outputs = ["value"]
intent = "Public accessor set_buffer used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_layout_copy"
inputs = []
outputs = ["value"]
intent = "Public accessor set_layout_copy used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::take_storage_from"
inputs = []
outputs = ["value"]
intent = "Public accessor take_storage_from used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::take_trace_from"
inputs = []
outputs = ["value"]
intent = "Public accessor take_trace_from used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_name_text"
inputs = []
outputs = ["value"]
intent = "Public accessor set_name_text used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::assign_rowrank"
inputs = []
outputs = ["value"]
intent = "Public accessor assign_rowrank used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::rowrank_value"
inputs = []
outputs = ["value"]
intent = "Public accessor rowrank_value used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::assign_diag"
inputs = []
outputs = ["value"]
intent = "Public accessor assign_diag used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::assign_tag_flags"
inputs = []
outputs = ["value"]
intent = "Public accessor assign_tag_flags used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::assign_dtype"
inputs = []
outputs = ["value"]
intent = "Public accessor assign_dtype used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_count"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_count used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_layout"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_layout used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_data_mut"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_data_mut used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_data_view"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_data_view used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_nbytes_at"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_nbytes_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_keep_at"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_keep_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_qnums_at"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_qnums_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::sector_signflip_at"
inputs = []
outputs = ["value"]
intent = "Public accessor sector_signflip_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_sector_signflip_at"
inputs = []
outputs = ["value"]
intent = "Public accessor set_sector_signflip_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::set_sector_value_at"
inputs = []
outputs = ["value"]
intent = "Public accessor set_sector_value_at used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::replace_sector_buffer"
inputs = []
outputs = ["value"]
intent = "Public accessor replace_sector_buffer used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::share_sector_buffer"
inputs = []
outputs = ["value"]
intent = "Public accessor share_sector_buffer used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::retain_sectors"
inputs = []
outputs = ["value"]
intent = "Public accessor retain_sectors used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::group_sectors_by_qnums"
inputs = []
outputs = ["value"]
intent = "Public accessor group_sectors_by_qnums used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::UniTensor::apply_sector_signs"
inputs = []
outputs = ["value"]
intent = "Public accessor apply_sector_signs used by sibling sites."
requires = []
ensures = []
invariant = []

[algorithm]
strategy = "DECLARATIVE_CONFIG"
time_complexity = "O(n)"
space_complexity = "O(n)"

[memory_and_effects]
memory_policy = "HEAP_ALLOWED"
ownership_model = "VALUE_COPY"
global_state = "FORBIDDEN"
mutation = "OWNED_STATE_MUTATION"
ambient_io = "NONE"
banned_ast = ["SHARED_MUTABLE_GLOBAL", "CROSS_PLANE_DIRECT_IMPORT"]

[failure_mode]
mode = "THROW_TYPED_ERROR"
error_domain = "cytnx::error"
