[identity]
schema_type = "RG"
state = "DRAFT"
law_rank = 0
target_node = "facade_bond_space.hpp"
role = "ADAPTER"
site_id = "facade_bond_space"
human_audit = "PENDING"

[identity.cka_binding]
domain = "facade"
aggregate = "bond"
action = "space"

[[allowed_imports]]
target = "impl/ssot/schema_tensor_define/schema_tensor_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "BondDir and SymmetryKind."

[[allowed_imports]]
target = "impl/ssot/schema_dtype_define/schema_dtype_define.hpp"
source_kind = "SSOT_TYPE_REF"
bond_id = "bind_presentation_ssot"
reason = "Dtype for Scalar."

[[allowed_imports]]
target = "<vector>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "quantum number lists."

[[allowed_imports]]
target = "<string>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "label helpers stay on the container."

[[allowed_imports]]
target = "<stdexcept>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "cytnx::error derives std::logic_error."

[[allowed_imports]]
target = "<initializer_list>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "baseline qnum list construction."

[[allowed_imports]]
target = "<utility>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "pair-list construction."

[[allowed_imports]]
target = "<algorithm>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "sort and adjacent duplicate scan."

[[allowed_imports]]
target = "<map>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "grouped combine pools equal quantum numbers."

[[allowed_imports]]
target = "<iostream>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "print_info writes presentation text."

[[allowed_imports]]
target = "<cstdint>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[allowed_imports]]
target = "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
source_kind = "LOCAL_SITE"
bond_id = "NONE"
reason = "Same-site header."

[[allowed_imports]]
target = "<numeric>"
source_kind = "EXTERNAL"
bond_id = "NONE"
reason = "Standard library header."

[[interfaces]]
symbol = "cytnx::Bond::clone"
inputs = []
outputs = ["Bond"]
intent = "Independent copy of one public Bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::dim"
inputs = []
outputs = ["uint64"]
intent = "Bond dimension."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond"
inputs = ["dim", "dir", "qnums", "degs", "syms"]
outputs = ["Bond"]
intent = "Construct a dense or symmetry Bond. Packed fixture rows stay on the compatibility constructor."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::operator="
inputs = ["rhs"]
outputs = ["Bond"]
intent = "Copy Bond values onto the receiver."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::init"
inputs = ["dim", "dir", "qnums", "degs", "syms"]
outputs = ["void"]
intent = "Reinitialize a dense or symmetry Bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::type"
inputs = []
outputs = ["BondDir"]
intent = "Bond direction. dir remains an alias of that value."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::dir"
inputs = []
outputs = ["BondDir"]
intent = "Bond direction used by current callers."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::qnums"
inputs = []
outputs = ["qnums"]
intent = "Const reference to stored quantum-number rows."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::qnums_clone"
inputs = []
outputs = ["qnums"]
intent = "Independent copy of stored quantum-number rows."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::n_sym"
inputs = []
outputs = ["uint32"]
intent = "Symmetry count of one Bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::syms"
inputs = []
outputs = ["Symmetry"]
intent = "Const reference to stored symmetries."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::syms_clone"
inputs = []
outputs = ["Symmetry"]
intent = "Independent copy of stored symmetries."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::has_qnums"
inputs = []
outputs = ["bool"]
intent = "True when the Bond stores quantum-number rows."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::retype"
inputs = ["new_type"]
outputs = ["Bond"]
intent = "Return a clone with a changed direction. The source stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::redirect"
inputs = []
outputs = ["Bond"]
intent = "Return a clone with Ket and Bra flipped. Regular stays Regular. The source stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::combine_bond"
inputs = ["bd_in", "is_grp"]
outputs = ["Bond"]
intent = "Return a combined Bond. The source stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::combine_bond_"
inputs = ["bd_in", "is_grp"]
outputs = ["void"]
intent = "Mutate the caller with the combine rule."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::combine_bonds"
inputs = ["bds", "is_grp"]
outputs = ["Bond"]
intent = "Deprecated list form of combine_bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::get_unique_qnums"
inputs = ["counts"]
outputs = ["qnums"]
intent = "Unique quantum-number rows of a symmetry Bond."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::get_degeneracy"
inputs = ["qnum", "indices"]
outputs = ["uint64"]
intent = "Degeneracy of one quantum-number row."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::get_degeneracies"
inputs = []
outputs = ["degs"]
intent = "Const reference to stored degeneracies."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::get_fermion_parity"
inputs = ["qnum"]
outputs = ["fermionParity"]
intent = "XOR of per-symmetry parities for one quantum-number row."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::group_duplicates"
inputs = ["mapper"]
outputs = ["Bond"]
intent = "Return a grouped clone and the old-to-new index mapper. The source stays unchanged."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::has_duplicate_qnums"
inputs = []
outputs = ["bool"]
intent = "True when sorted quantum-number rows contain an adjacent duplicate."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::calc_reverse_qnums"
inputs = []
outputs = ["qnums"]
intent = "Apply each symmetry reverse rule to the matching column."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::save"
inputs = ["fname"]
outputs = ["void"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::load"
inputs = ["fname"]
outputs = ["Bond"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::operator=="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Compare Bond values, including qnums and degeneracies when degeneracies exist."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::operator!="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Opposite of Bond equality."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::operator*"
inputs = ["rhs"]
outputs = ["Bond"]
intent = "Same result as combine_bond with default grouping."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::set_type"
inputs = ["new_type"]
outputs = ["void"]
intent = "Mutate the caller direction under the baseline checks."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Bond::clear_type"
inputs = []
outputs = ["void"]
intent = "Mutate the caller to Regular. A symmetry Bond with quantum numbers faults."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::kind"
inputs = []
outputs = ["SymmetryKind"]
intent = "Symmetry kind of one public Symmetry."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry"
inputs = ["kind", "n", "stype"]
outputs = ["Symmetry"]
intent = "Construct a Symmetry. Default construction is U1 with n equal to 1."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::init"
inputs = ["stype", "n"]
outputs = ["void"]
intent = "Rebuild the receiver as the requested symmetry kind."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::u1"
inputs = []
outputs = ["Symmetry"]
intent = "U1 factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::zn"
inputs = ["n"]
outputs = ["Symmetry"]
intent = "Zn factory. n must be greater than 1."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::fermion_parity"
inputs = []
outputs = ["Symmetry"]
intent = "Fermion parity factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::fermion_number"
inputs = []
outputs = ["Symmetry"]
intent = "Fermion number factory."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::clone"
inputs = []
outputs = ["Symmetry"]
intent = "Independent copy of one Symmetry."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::n"
inputs = []
outputs = ["int"]
intent = "Stored n of one Symmetry."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::stype"
inputs = []
outputs = ["int"]
intent = "Baseline type id of the current kind."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::stype_str"
inputs = []
outputs = ["string"]
intent = "Kind name: U1, Z plus n, fP, or f#."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::check_qnum"
inputs = ["qnum"]
outputs = ["bool"]
intent = "True when one quantum number is in the valid range of this kind."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::check_qnums"
inputs = ["qnums"]
outputs = ["bool"]
intent = "True when every quantum number is in the valid range. An empty list is true."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::combine_rule"
inputs = ["inL", "inR", "is_reverse"]
outputs = ["qnum"]
intent = "Combine two quantum numbers or two quantum-number lists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::combine_rule_"
inputs = ["out", "inL", "inR", "is_reverse"]
outputs = ["void"]
intent = "Write the combined quantum number into the supplied output."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::reverse_rule_"
inputs = ["out", "in"]
outputs = ["void"]
intent = "Write the reversed quantum number into the supplied output."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::reverse_rule"
inputs = ["in"]
outputs = ["qnum"]
intent = "Return the reversed quantum number."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::get_fermion_parity"
inputs = ["in_qnum"]
outputs = ["fermionParity"]
intent = "Fermion parity of one quantum number."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::is_fermionic"
inputs = []
outputs = ["bool"]
intent = "True for fermion parity and fermion number."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::save"
inputs = ["fname"]
outputs = ["void"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::load"
inputs = ["fname"]
outputs = ["Symmetry"]
intent = "Named gap until persistence exists."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::print_info"
inputs = []
outputs = ["void"]
intent = "Write kind, combine rule, and reverse rule text."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::operator=="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Compare kind and n."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Symmetry::operator!="
inputs = ["rhs"]
outputs = ["bool"]
intent = "Opposite of Symmetry equality."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Accessor::all"
inputs = []
outputs = ["Accessor"]
intent = "Full-axis accessor."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Scalar::real"
inputs = []
outputs = ["double"]
intent = "Real part of a public Scalar."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::error"
inputs = []
outputs = ["value"]
intent = "Public typed error used by sibling sites."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Accessor"
inputs = []
outputs = ["value"]
intent = "Public accessor value used by labeled access."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Accessor::range"
inputs = []
outputs = ["value"]
intent = "Half-open axis range used by labeled access."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Accessor::index"
inputs = []
outputs = ["value"]
intent = "Single-index accessor used by labeled access."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Accessor::spec"
inputs = []
outputs = ["value"]
intent = "Stored accessor coordinates used by labeled access."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Scalar"
inputs = []
outputs = ["value"]
intent = "Public scalar value used by arithmetic."
requires = []
ensures = []
invariant = []

[[interfaces]]
symbol = "cytnx::Scalar::imag"
inputs = []
outputs = ["value"]
intent = "Imaginary part of a public Scalar."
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
