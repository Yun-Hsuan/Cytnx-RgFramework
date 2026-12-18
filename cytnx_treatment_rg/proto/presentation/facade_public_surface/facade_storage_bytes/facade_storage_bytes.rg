[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_storage_bytes.hpp"
role = "ADAPTER"
site_id = "facade_storage_bytes"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "storage"
action = "bytes"

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_storage_to_unitensor"
reason = "Storage reads UniTensor public buffer methods."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "SAME_PLANE_PORT"
bond_id = "edge_storage_to_bond"
reason = "Storage reads public Scalar and error."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Dtype."

[[allowed_imports]]
target = "impl/ssot/schema_layout_define/schema_layout_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "RankNLayout and dtype_nbytes."

[[allowed_imports]]
target = "impl/ssot/schema_handle_define/schema_handle_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Buffer handle and dense buffer view."

[[allowed_imports]]
target = "<memory>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "shared buffer ownership."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "from_vector input."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "dtype_str and device_str."

[[allowed_imports]]
target = "<variant>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "as_storage_variant result."

[[allowed_imports]]
target = "<complex>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_storage_bytes/facade_storage_bytes.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<cmath>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<cstring>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<iostream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "<type_traits>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."


[[allowed_imports]]
target = "impl/connectors/conn_presentation_memory/protocol_adapt_forward/protocol_adapt_forward.hpp"
source_kind = "CROSS_PLANE_CONNECTOR"
bond_id = "conn_presentation_memory"
reason = "Allocate owned ArenaLease bytes; never import impl/memory_layout."

[[interfaces]]
symbol = "cytnx::Storage"
inputs = ["size", "dtype", "device", "init_zero"]
outputs = ["Storage"]
intent = "Public contiguous byte container with no rank or shape."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::init"
inputs = ["size", "dtype", "device", "init_zero"]
outputs = ["void"]
intent = "Allocate size elements of the requested dtype."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::operator="
inputs = ["rhs"]
outputs = ["Storage"]
intent = "Share the source buffer."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::from_vector"
inputs = ["values", "device"]
outputs = ["Storage"]
intent = "Copy vector elements into a new Storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::dtype"
inputs = []
outputs = ["Dtype"]
intent = "Return the stored dtype."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::dtype_str"
inputs = []
outputs = ["string"]
intent = "Return the stored dtype name."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::device"
inputs = []
outputs = ["int"]
intent = "Return the stored device id."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::device_str"
inputs = []
outputs = ["string"]
intent = "Return the stored device name."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::size"
inputs = []
outputs = ["uint64"]
intent = "Return the element count."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::print_info"
inputs = []
outputs = ["void"]
intent = "Print dtype, device, and size."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::print"
inputs = []
outputs = ["void"]
intent = "Print storage info and elements."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::at"
inputs = ["index"]
outputs = ["element"]
intent = "Return a reference or proxy for one element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::back"
inputs = []
outputs = ["element"]
intent = "Return the last element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::data"
inputs = []
outputs = ["pointer"]
intent = "Return the live byte address."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::get_item"
inputs = ["index"]
outputs = ["Scalar"]
intent = "Return one element as Scalar."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::set_item"
inputs = ["index", "value"]
outputs = ["void"]
intent = "Write one element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::operator()"
inputs = ["index"]
outputs = ["proxy"]
intent = "Return an assignable element proxy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::append"
inputs = ["value"]
outputs = ["void"]
intent = "Grow by one element and store the converted value."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::resize"
inputs = ["newsize"]
outputs = ["void"]
intent = "Keep the leading elements and zero-fill growth."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::fill"
inputs = ["value"]
outputs = ["void"]
intent = "Write one value into every element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::set_zeros"
inputs = []
outputs = ["void"]
intent = "Write zero into every element."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::clone"
inputs = []
outputs = ["Storage"]
intent = "Return an independent byte copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::astype"
inputs = ["dtype"]
outputs = ["Storage"]
intent = "Return the same object when the dtype matches, otherwise a converted copy."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::real"
inputs = []
outputs = ["Storage"]
intent = "Return the real part of a complex Storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::imag"
inputs = []
outputs = ["Storage"]
intent = "Return the imaginary part of a complex Storage."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::to"
inputs = ["device"]
outputs = ["Storage"]
intent = "Return the same object on the same device. Non-CPU stays a named GPU gap."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::to_"
inputs = ["device"]
outputs = ["void"]
intent = "Move to the requested device. Non-CPU stays a named GPU gap."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::operator=="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Compare element values."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::operator!="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Return the negation of value equality."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::as_storage_variant"
inputs = []
outputs = ["StorageVariant"]
intent = "Return a dtype-keyed variant. Empty Storage is rejected."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::save"
inputs = ["path"]
outputs = ["void"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::to_file"
inputs = ["path"]
outputs = ["void"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::load"
inputs = ["path"]
outputs = ["Storage"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Storage::from_file"
inputs = ["path", "dtype", "count"]
outputs = ["Storage"]
intent = "Named gap until persistence exists."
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
