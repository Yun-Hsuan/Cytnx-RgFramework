#include "impl/presentation/facade_public_surface/facade_ncon_launch/facade_ncon_launch.hpp"
#include <algorithm>
#include <map>
#include <stack>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

namespace cytnx {

UniTensor ncon(const std::vector<UniTensor>& tensor_list,
               const std::vector<std::vector<std::int64_t>>& connect_list, bool check_network,
               bool optimize, std::vector<std::int64_t> cont_order,
               const std::vector<std::string>& out_labels) {
  if (tensor_list.size() != connect_list.size()) {
    throw error("ncon tensor list and connect list sizes differ.");
  }
  std::vector<std::string> alias;
  std::vector<std::vector<std::string>> labels;
  std::map<std::int64_t, std::vector<std::uint64_t>> posbond2tensor;
  for (std::size_t i = 0; i < tensor_list.size(); ++i) {
    alias.push_back("t" + std::to_string(i));
    std::vector<std::string> label;
    for (std::int64_t item : connect_list[i]) label.push_back(std::to_string(item));
    labels.push_back(label);
  }
  std::vector<std::int64_t> positive;
  for (std::size_t i = 0; i < connect_list.size(); ++i) {
    for (std::size_t j = 0; j < connect_list[i].size(); ++j) {
      if (connect_list[i][j] > 0) {
        positive.push_back(connect_list[i][j]);
        posbond2tensor[connect_list[i][j]].push_back(i);
      }
    }
  }
  if (cont_order.empty()) {
    cont_order = positive;
    std::sort(cont_order.begin(), cont_order.end());
    cont_order.erase(std::unique(cont_order.begin(), cont_order.end()), cont_order.end());
  }
  if (check_network) {
    for (std::size_t i = 0; i < connect_list.size(); ++i) {
      for (std::int64_t item : connect_list[i]) {
        if (item > 0 && posbond2tensor[item].size() != 2) {
          throw error("connect list contains not exactly two positive same number.");
        }
      }
    }
  }
  std::stack<std::string> st;
  std::vector<char> vis(tensor_list.size(), 0);
  for (std::int64_t key : cont_order) {
    if (posbond2tensor[key].size() < 2) {
      throw error("connect list contains not exactly two positive same number.");
    }
    const std::int64_t ta = static_cast<std::int64_t>(posbond2tensor[key][0]);
    const std::int64_t tb = static_cast<std::int64_t>(posbond2tensor[key][1]);
    if (!vis[static_cast<std::size_t>(ta)] || !vis[static_cast<std::size_t>(tb)]) st.push("*");
    if (!vis[static_cast<std::size_t>(ta)]) st.push("t" + std::to_string(ta));
    if (!vis[static_cast<std::size_t>(tb)]) st.push("t" + std::to_string(tb));
    vis[static_cast<std::size_t>(ta)] = 1;
    vis[static_cast<std::size_t>(tb)] = 1;
  }
  for (std::size_t i = 0; i < tensor_list.size(); ++i) {
    if (!vis[i]) {
      st.push("*");
      st.push("t" + std::to_string(i));
      vis[i] = 1;
    }
  }
  std::string str_order;
  if (!st.empty()) {
    str_order.append(st.top());
    st.pop();
  }
  std::string op[2];
  std::int64_t oprcnt = 0;
  std::int64_t needed = static_cast<std::int64_t>(tensor_list.size()) - 1;
  while (!st.empty()) {
    std::string ele = st.top();
    st.pop();
    if (ele != "*") {
      op[oprcnt] = ele;
      oprcnt += 1;
    } else {
      if (oprcnt == 2) {
        str_order.append(",(" + op[0] + "," + op[1] + "))");
        needed -= 1;
      } else if (oprcnt == 1) {
        str_order.append("," + op[0] + ")");
      }
      oprcnt = 0;
    }
  }
  if (needed > 0) str_order = std::string(static_cast<std::size_t>(needed), '(') + str_order;
  Network net;
  net.construct(alias, labels, out_labels, 1, str_order, optimize);
  for (std::size_t i = 0; i < tensor_list.size(); ++i) {
    net.put_uni_tensor(i, tensor_list[i]);
  }
  UniTensor out;
  if (!optimize) {
    out = net.launch();
  } else {
    net.set_order(true, "");
    out = net.launch();
  }
  if (!out_labels.empty()) out.relabel_(out_labels);
  return out;
}

}  // namespace cytnx
