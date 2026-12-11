#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

inline constexpr int k_network_void = -1;
inline constexpr int k_network_regular = 0;
inline constexpr int k_network_fermion = 1;

class Network {
 public:
  Network();
  Network(const Network& rhs);
  Network& operator=(const Network& rhs);
  explicit Network(const std::string& fname, int network_type = k_network_regular);

  void from_file(const std::string& fname, int network_type = k_network_regular);
  void from_string(const std::vector<std::string>& contents, int network_type = k_network_regular);

  static Network contract(const std::vector<UniTensor>& tensors, const std::string& tout,
                          const std::vector<std::string>& alias = {},
                          const std::string& contract_order = "");
  void contract_plan(const std::vector<UniTensor>& tensors, const std::string& tout,
                     const std::vector<std::string>& alias = {},
                     const std::string& contract_order = "");

  void rm_uni_tensor(const std::string& name);
  void rm_uni_tensor(std::uint64_t idx);
  void rm_uni_tensors(const std::vector<std::string>& names);

  void put_uni_tensor(const std::string& name, const UniTensor& tensor,
                      const std::vector<std::string>& label_order = {});
  void put_uni_tensor(std::uint64_t idx, const UniTensor& tensor,
                      const std::vector<std::string>& label_order = {});
  void permute(const std::string& name, const std::vector<std::string>& label_order);
  void put_uni_tensors(const std::vector<std::string>& names,
                       const std::vector<UniTensor>& tensors);

  std::string get_optimal_order(int network_type = k_network_regular);
  std::string get_order() const;
  void set_order(bool optimal, const std::string& contract_order = "");
  UniTensor launch(int network_type = k_network_regular);

  void construct(const std::vector<std::string>& alias,
                 const std::vector<std::vector<std::string>>& labels,
                 const std::vector<std::string>& outlabel = {}, std::int64_t outrk = 0,
                 const std::string& order = "", bool optim = false,
                 int network_type = k_network_regular);
  void clear();
  Network clone() const;
  void print_net() const;
  void save_file(const std::string& fname) const;

 public:
  struct State {
    int network_type = k_network_void;
    std::string filename;
    std::vector<UniTensor> tensors;
    std::vector<std::string> tout_labels;
    std::int64_t tout_ibond = 0;
    std::vector<std::string> order_tokens;
    std::string order_line;
    std::vector<std::vector<std::string>> label_arr;
    std::vector<std::int64_t> ibond_nums;
    std::vector<std::string> names;
    std::map<std::string, std::uint64_t> name2pos;
  };

 private:
  std::shared_ptr<State> state_;
  void require_regular() const;
};

}  // namespace cytnx
