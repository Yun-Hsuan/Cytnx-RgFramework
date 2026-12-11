#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

inline constexpr int k_gncon_void = -1;
inline constexpr int k_gncon_regular = 0;
inline constexpr int k_gncon_fermion = 1;

class Gncon {
 public:
  Gncon();
  Gncon(const Gncon& rhs);
  Gncon& operator=(const Gncon& rhs);
  explicit Gncon(const std::string& fname, int gncon_type = k_gncon_regular);

  void from_file(const std::string& fname, int gncon_type = k_gncon_regular);
  void from_string(const std::vector<std::string>& contents, int gncon_type = k_gncon_regular);

  static Gncon contract(const std::vector<UniTensor>& tensors, const std::string& tout,
                        const std::vector<std::string>& alias = {},
                        const std::string& contract_order = "");
  void contract_plan(const std::vector<UniTensor>& tensors, const std::string& tout,
                     const std::vector<std::string>& alias = {},
                     const std::string& contract_order = "");

  void put_uni_tensor(const std::string& name, const UniTensor& tensor);
  void put_uni_tensor(std::uint64_t idx, const UniTensor& tensor);
  void put_uni_tensors(const std::vector<std::string>& names, const std::vector<UniTensor>& tensors);

  std::string get_optimal_order(int gncon_type = k_gncon_regular);
  UniTensor launch(bool optimal = false, const std::string& contract_order = "",
                   int gncon_type = k_gncon_regular);
  void clear();
  Gncon clone() const;
  void print_net() const;
  void save_file(const std::string& fname) const;

 public:
  struct State {
    int gncon_type = k_gncon_void;
    std::string filename;
    std::vector<UniTensor> tensors;
    std::vector<std::string> tout_labels;
    std::int64_t tout_ibond = 0;
    std::vector<std::vector<std::pair<std::string, std::string>>> table;
    std::vector<std::string> order_tokens;
    std::vector<std::vector<std::string>> label_arr;
    std::vector<std::int64_t> ibond_nums;
    std::vector<std::string> names;
    std::map<std::string, std::uint64_t> name2pos;
  };
  std::shared_ptr<State> state_;
  void require_regular() const;
};

}  // namespace cytnx
