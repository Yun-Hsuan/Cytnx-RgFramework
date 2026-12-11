#include "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.hpp"
#include <algorithm>
#include <map>
#include <utility>
#include "impl/presentation/facade_public_surface/facade_bond_space/facade_bond_space.hpp"

namespace cytnx {
namespace network_order {
namespace {

struct Pseudo {
  std::vector<std::string> labels;
  std::vector<std::uint64_t> shape;
  double cost = 0;
  std::string accu;
  std::size_t adj = 0;
};

bool share_label(const Pseudo& a, const Pseudo& b) {
  for (const std::string& x : a.labels) {
    for (const std::string& y : b.labels) {
      if (x == y) return true;
    }
  }
  return false;
}

double pair_cost(const Pseudo& a, const Pseudo& b) {
  double cost = 1;
  for (std::uint64_t d : a.shape) cost *= static_cast<double>(d);
  for (std::uint64_t d : b.shape) cost *= static_cast<double>(d);
  for (std::size_t j = 0; j < b.labels.size(); ++j) {
    for (const std::string& x : a.labels) {
      if (x == b.labels[j] && j < b.shape.size() && b.shape[j] != 0) {
        cost /= static_cast<double>(b.shape[j]);
        break;
      }
    }
  }
  return cost + a.cost + b.cost;
}

Pseudo merge_pseudo(const Pseudo& a, const Pseudo& b) {
  Pseudo out;
  out.cost = pair_cost(a, b);
  std::vector<char> drop_a(a.labels.size(), 0);
  std::vector<char> drop_b(b.labels.size(), 0);
  for (std::size_t i = 0; i < a.labels.size(); ++i) {
    for (std::size_t j = 0; j < b.labels.size(); ++j) {
      if (a.labels[i] == b.labels[j]) {
        drop_a[i] = 1;
        drop_b[j] = 1;
      }
    }
  }
  for (std::size_t i = 0; i < a.labels.size(); ++i) {
    if (!drop_a[i]) {
      out.labels.push_back(a.labels[i]);
      out.shape.push_back(i < a.shape.size() ? a.shape[i] : 1);
    }
  }
  for (std::size_t j = 0; j < b.labels.size(); ++j) {
    if (!drop_b[j]) {
      out.labels.push_back(b.labels[j]);
      out.shape.push_back(j < b.shape.size() ? b.shape[j] : 1);
    }
  }
  out.accu = "(" + a.accu + "," + b.accu + ")";
  return out;
}

}  // namespace

std::string search_order(const std::vector<UniTensor>& tensors,
                         const std::vector<std::string>& names) {
  if (tensors.size() > 64) throw error("optimal order supports at most 64 tensors.");
  if (tensors.size() < 2) throw error("need at least 2 nodes.");
  const std::size_t n = tensors.size();
  std::vector<Pseudo> leaves(n);
  for (std::size_t i = 0; i < n; ++i) {
    leaves[i].labels = tensors[i].labels();
    leaves[i].shape = tensors[i].shape();
    leaves[i].accu = names[i];
    leaves[i].adj = i;
  }
  std::vector<std::vector<char>> adj(n, std::vector<char>(n, 0));
  for (std::size_t i = 0; i < n; ++i) {
    for (std::size_t j = i + 1; j < n; ++j) {
      if (share_label(leaves[i], leaves[j])) {
        adj[i][j] = 1;
        adj[j][i] = 1;
      }
    }
  }
  std::vector<char> seen(n, 0);
  std::vector<std::vector<std::size_t>> comps;
  for (std::size_t i = 0; i < n; ++i) {
    if (seen[i]) continue;
    std::vector<std::size_t> comp;
    std::vector<std::size_t> stack = {i};
    seen[i] = 1;
    while (!stack.empty()) {
      const std::size_t cur = stack.back();
      stack.pop_back();
      comp.push_back(cur);
      for (std::size_t k = 0; k < n; ++k) {
        if (adj[cur][k] && !seen[k]) {
          seen[k] = 1;
          stack.push_back(k);
        }
      }
    }
    comps.push_back(comp);
  }
  std::vector<Pseudo> results;
  for (const auto& comp : comps) {
    std::map<std::size_t, Pseudo> alive;
    for (std::size_t idx : comp) alive[idx] = leaves[idx];
    std::size_t next_adj = n;
    std::vector<std::vector<char>> graph = adj;
    while (alive.size() > 1) {
      bool found = false;
      double best_cost = 0;
      std::size_t best_l = 0;
      std::size_t best_r = 0;
      for (auto it = alive.begin(); it != alive.end(); ++it) {
        for (auto jt = std::next(it); jt != alive.end(); ++jt) {
          const std::size_t a = std::min(it->first, jt->first);
          const std::size_t b = std::max(it->first, jt->first);
          if (a >= graph.size() || b >= graph.size() || !graph[a][b]) continue;
          const double cost = pair_cost(alive[a], alive[b]);
          if (!found || cost < best_cost ||
              (cost == best_cost && (a < best_l || (a == best_l && b < best_r)))) {
            found = true;
            best_cost = cost;
            best_l = a;
            best_r = b;
          }
        }
      }
      if (!found) break;
      Pseudo merged = merge_pseudo(alive[best_l], alive[best_r]);
      merged.adj = next_adj++;
      graph.push_back(std::vector<char>(graph.size() + 1, 0));
      for (auto& row : graph) row.resize(graph.size(), 0);
      for (const auto& item : alive) {
        if (item.first == best_l || item.first == best_r) continue;
        if (share_label(merged, item.second) ||
            (best_l < graph.size() && item.first < graph.size() &&
             (graph[best_l][item.first] || graph[best_r][item.first]))) {
          graph[merged.adj][item.first] = 1;
          graph[item.first][merged.adj] = 1;
        }
      }
      alive.erase(best_l);
      alive.erase(best_r);
      alive[merged.adj] = merged;
    }
    results.push_back(alive.begin()->second);
  }
  Pseudo root = results.front();
  for (std::size_t i = 1; i < results.size(); ++i) root = merge_pseudo(root, results[i]);
  return root.accu;
}

}  // namespace network_order
}  // namespace cytnx

#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"
#include "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_order_search/network_order_search.hpp"
#include "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.hpp"
#include <fstream>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

namespace cytnx {

namespace {

struct Node {
  int left = -1;
  int right = -1;
  int base = -1;
  std::string name;
  UniTensor value;
};

std::vector<Node> build_default(const std::vector<std::string>& names) {
  if (names.size() < 2) throw error("Need at least 2 tensors for contraction.");
  std::vector<Node> nodes;
  int left = -1;
  for (std::size_t i = 0; i < names.size(); ++i) {
    Node leaf;
    leaf.base = static_cast<int>(i);
    leaf.name = names[i];
    nodes.push_back(leaf);
    const int leaf_id = static_cast<int>(nodes.size() - 1);
    if (i == 0) {
      left = leaf_id;
      continue;
    }
    Node parent;
    parent.left = left;
    parent.right = leaf_id;
    parent.name = "(" + nodes[static_cast<std::size_t>(left)].name + "," + leaf.name + ")";
    nodes.push_back(parent);
    left = static_cast<int>(nodes.size() - 1);
  }
  return nodes;
}

std::vector<Node> build_tokens(const Network::State& st) {
  if (st.names.size() < 2) throw error("contraction tree should contain >=2 tensors.");
  if (st.order_tokens.empty()) throw error("Cannot have empty tokens.");
  std::vector<Node> nodes;
  for (std::size_t i = 0; i < st.names.size(); ++i) {
    Node leaf;
    leaf.base = static_cast<int>(i);
    leaf.name = st.names[i];
    nodes.push_back(leaf);
  }
  std::stack<int> stk;
  std::stack<char> ops;
  auto combine = [&]() {
    if (stk.size() < 2) throw error("ORDER tokens cannot form a pair.");
    const int right = stk.top();
    stk.pop();
    const int left = stk.top();
    stk.pop();
    Node parent;
    parent.left = left;
    parent.right = right;
    parent.name = "(" + nodes[static_cast<std::size_t>(left)].name + "," +
                  nodes[static_cast<std::size_t>(right)].name + ")";
    nodes.push_back(parent);
    stk.push(static_cast<int>(nodes.size() - 1));
  };
  for (const std::string& raw : st.order_tokens) {
    std::string tok = raw;
    const auto first = tok.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) continue;
    const auto last = tok.find_last_not_of(" \t\r\n");
    tok = tok.substr(first, last - first + 1);
    if (tok == "(") {
      ops.push('(');
    } else if (tok == ")") {
      if (!ops.empty()) {
        char top = ops.top();
        while (top != '(') {
          ops.pop();
          combine();
          if (!ops.empty()) top = ops.top();
          else break;
        }
      }
      if (!ops.empty()) ops.pop();
    } else if (tok == ",") {
      if (!ops.empty()) {
        char top = ops.top();
        while (top != '(' && top != ')') {
          ops.pop();
          combine();
          if (!ops.empty()) top = ops.top();
          else break;
        }
      }
      ops.push(',');
    } else {
      auto it = st.name2pos.find(tok);
      if (it == st.name2pos.end()) throw error("tokens contain invalid TN name.");
      stk.push(static_cast<int>(it->second));
    }
  }
  while (!ops.empty()) {
    ops.pop();
    combine();
  }
  if (nodes.size() == st.names.size()) throw error("ORDER tokens did not build a tree.");
  return nodes;
}

UniTensor walk_contract(std::vector<Node>& nodes) {
  const int root = static_cast<int>(nodes.size() - 1);
  std::stack<int> stk;
  int cur = root;
  bool ict = true;
  do {
    while (cur >= 0) {
      if (nodes[static_cast<std::size_t>(cur)].right >= 0) {
        stk.push(nodes[static_cast<std::size_t>(cur)].right);
      }
      stk.push(cur);
      cur = nodes[static_cast<std::size_t>(cur)].left;
    }
    cur = stk.top();
    stk.pop();
    ict = true;
    Node& node = nodes[static_cast<std::size_t>(cur)];
    if (node.right >= 0 && !stk.empty() && stk.top() == node.right) {
      stk.pop();
      stk.push(cur);
      cur = node.right;
      ict = false;
    }
    if (ict) {
      if (node.right >= 0 && node.left >= 0) {
        node.value = nodes[static_cast<std::size_t>(node.left)].value.contract(
            nodes[static_cast<std::size_t>(node.right)].value);
      }
      cur = -1;
    }
  } while (!stk.empty());
  return nodes.back().value;
}

void check_ready(const Network::State& st) {
  if (st.tensors.empty()) throw error("Cannot find optimal order/Launch for an un-initialize network.");
  if (st.tensors.size() < 2) {
    throw error("Network should contain >=2 tensors to find optimal order/Launch.");
  }
  for (std::size_t i = 0; i < st.tensors.size(); ++i) {
    if (st.tensors[i].is_void()) throw error("tensor is not set.");
  }
  const int device = st.tensors[0].device();
  const int kind = st.tensors[0].uten_type();
  for (std::size_t i = 1; i < st.tensors.size(); ++i) {
    if (st.tensors[i].device() != device) throw error("tensors on different devices.");
    if (st.tensors[i].uten_type() != kind) throw error("tensors of different unitensor types.");
  }
}

}  // namespace

Network::Network() : state_(std::make_shared<State>()) {}
Network::Network(const Network& rhs) : state_(rhs.state_) {}
Network& Network::operator=(const Network& rhs) {
  state_ = rhs.state_;
  return *this;
}
Network::Network(const std::string& fname, int network_type) : state_(std::make_shared<State>()) {
  from_file(fname, network_type);
}

void Network::require_regular() const {
  if (!state_ || state_->network_type != k_network_regular) {
    throw error("call from uninitialized network.");
  }
}

void Network::from_file(const std::string& fname, int network_type) {
  if (network_type != k_network_regular) {
    throw error("[Developing] currently only support regular type network.");
  }
  std::ifstream in(fname);
  if (!in.is_open()) throw error("Error in opening network file.");
  std::vector<std::string> contents;
  std::string line;
  std::uint64_t lines = 0;
  while (lines < 1024) {
    ++lines;
    if (!std::getline(in, line)) break;
    contents.push_back(line);
    if (in.eof()) break;
  }
  if (!in.eof()) {
    std::string extra;
    if (std::getline(in, extra)) {
      throw error("network file exceed the maxinum allowed lines, MAXLINES=1024");
    }
  }
  from_string(contents, network_type);
  state_->filename = fname;
}

void Network::from_string(const std::vector<std::string>& contents, int network_type) {
  if (network_type != k_network_regular) {
    throw error("[Developing] currently only support regular type network.");
  }
  if (!state_) state_ = std::make_shared<State>();
  if (state_.use_count() > 1) state_ = std::make_shared<State>(*state_);
  network_parse::parse_from_string(*state_, contents);
}

Network Network::contract(const std::vector<UniTensor>& tensors, const std::string& tout,
                          const std::vector<std::string>& alias, const std::string& contract_order) {
  Network out;
  out.state_->network_type = k_network_regular;
  out.contract_plan(tensors, tout, alias, contract_order);
  return out;
}

void Network::contract_plan(const std::vector<UniTensor>& tensors, const std::string& tout,
                            const std::vector<std::string>& alias,
                            const std::string& contract_order) {
  if (!state_) state_ = std::make_shared<State>();
  network_parse::parse_contract_plan(*state_, tensors, tout, alias, contract_order);
}

void Network::rm_uni_tensor(std::uint64_t idx) {
  require_regular();
  if (idx >= state_->tensors.size()) throw error("index out of range.");
  state_->tensors[idx] = UniTensor();
}

void Network::rm_uni_tensor(const std::string& name) {
  require_regular();
  auto it = state_->name2pos.find(name);
  if (it == state_->name2pos.end()) throw error("Cannot find the tensor name in current network.");
  rm_uni_tensor(it->second);
}

void Network::rm_uni_tensors(const std::vector<std::string>& names) {
  for (const std::string& name : names) rm_uni_tensor(name);
}

void Network::put_uni_tensor(std::uint64_t idx, const UniTensor& tensor,
                             const std::vector<std::string>& label_order) {
  require_regular();
  if (idx >= state_->tensors.size()) throw error("index out of range.");
  UniTensor stored = label_order.empty() ? tensor : tensor.permute(label_order);
  if (state_->label_arr[idx].size() != stored.rank()) {
    throw error("the rank of input UniTensor does not match the definition in network file.");
  }
  state_->tensors[idx] = stored;
}

void Network::put_uni_tensor(const std::string& name, const UniTensor& tensor,
                             const std::vector<std::string>& label_order) {
  require_regular();
  auto it = state_->name2pos.find(name);
  if (it == state_->name2pos.end()) throw error("Cannot find the tensor name in current network.");
  put_uni_tensor(it->second, tensor, label_order);
}

void Network::permute(const std::string& name, const std::vector<std::string>& label_order) {
  require_regular();
  auto it = state_->name2pos.find(name);
  if (it == state_->name2pos.end()) throw error("Cannot find the tensor name in current network.");
  if (state_->tensors[it->second].is_void()) throw error("tensor is not set.");
  state_->tensors[it->second] = state_->tensors[it->second].permute(label_order);
}

void Network::put_uni_tensors(const std::vector<std::string>& names,
                              const std::vector<UniTensor>& tensors) {
  if (names.size() != tensors.size()) {
    throw error("total number of names does not match number of input UniTensors.");
  }
  for (std::size_t i = 0; i < names.size(); ++i) put_uni_tensor(names[i], tensors[i]);
}

std::string Network::get_optimal_order(int network_type) {
  if (network_type != k_network_regular) {
    throw error("[Developing] currently only support regular type network.");
  }
  require_regular();
  check_ready(*state_);
  return network_order::search_order(state_->tensors, state_->names);
}

std::string Network::get_order() const {
  require_regular();
  if (!state_->order_line.empty()) return state_->order_line;
  return "No optimal or user specified order found.";
}

void Network::set_order(bool optimal, const std::string& contract_order) {
  require_regular();
  state_->order_tokens.clear();
  if (optimal) {
    check_ready(*state_);
    const std::string found = get_optimal_order();
    state_->order_line = found;
    state_->order_tokens = network_parse::parse_order(found);
  } else {
    state_->order_line = contract_order;
    if (!contract_order.empty()) state_->order_tokens = network_parse::parse_order(contract_order);
  }
}

UniTensor Network::launch(int network_type) {
  if (network_type != k_network_regular) {
    throw error("[Developing] currently only support regular type network.");
  }
  require_regular();
  check_ready(*state_);
  std::vector<Node> nodes =
      state_->order_tokens.empty() ? build_default(state_->names) : build_tokens(*state_);
  for (std::size_t i = 0; i < state_->tensors.size(); ++i) {
    nodes[i].value = state_->tensors[i].relabel(state_->label_arr[i]);
  }
  UniTensor out = walk_contract(nodes);
  if (!state_->tout_labels.empty()) {
    out.permute_(state_->tout_labels, state_->tout_ibond);
  }
  return out;
}

void Network::construct(const std::vector<std::string>& alias,
                        const std::vector<std::vector<std::string>>& labels,
                        const std::vector<std::string>& outlabel, std::int64_t outrk,
                        const std::string& order, bool optim, int network_type) {
  if (network_type != k_network_regular) {
    throw error("[Developing] currently only support regular type network.");
  }
  if (!state_) state_ = std::make_shared<State>();
  if (state_.use_count() > 1) state_ = std::make_shared<State>();
  network_parse::parse_construct(*state_, alias, labels, outlabel, outrk, order);
  (void)optim;
}

void Network::clear() {
  if (!state_) state_ = std::make_shared<State>();
  network_parse::clear_state(*state_);
}

Network Network::clone() const {
  Network out;
  out.state_ = std::make_shared<State>(*state_);
  return out;
}

void Network::print_net() const {
  std::cout << "==== Network ====\n";
  if (!state_ || state_->tensors.empty()) {
    std::cout << "      Empty      \n";
    return;
  }
  for (std::size_t i = 0; i < state_->tensors.size(); ++i) {
    std::cout << "[" << (state_->tensors[i].is_void() ? "x" : "o") << "] " << state_->names[i]
              << " : ";
    for (const std::string& label : state_->label_arr[i]) std::cout << label << " ";
    std::cout << "\n";
  }
  std::cout << "TOUT : ";
  for (const std::string& label : state_->tout_labels) std::cout << label << " ";
  std::cout << "\nORDER : ";
  for (const std::string& tok : state_->order_tokens) std::cout << tok;
  std::cout << "\n=================\n";
}

void Network::save_file(const std::string& fname) const {
  require_regular();
  if (state_->label_arr.empty()) throw error("Cannot save empty network to network file!");
  std::ofstream out(fname + ".net", std::ios::out | std::ios::trunc);
  if (!out.is_open()) throw error("Cannot open/create network file.");
  for (std::size_t i = 0; i < state_->label_arr.size(); ++i) {
    out << state_->names[i] << " : ";
    for (std::size_t j = 0; j < state_->label_arr[i].size(); ++j) {
      out << state_->label_arr[i][j];
      if (j + 1 != state_->label_arr[i].size()) out << ",";
    }
    out << "\n";
  }
  out << "TOUT : ";
  for (std::int64_t i = 0; i < state_->tout_ibond; ++i) {
    out << state_->tout_labels[static_cast<std::size_t>(i)];
    if (i + 1 != state_->tout_ibond) out << ",";
  }
  if (!state_->tout_labels.empty()) out << ";";
  for (std::size_t i = static_cast<std::size_t>(state_->tout_ibond); i < state_->tout_labels.size();
       ++i) {
    out << state_->tout_labels[i];
    if (i + 1 != state_->tout_labels.size()) out << ",";
  }
  out << "\n";
  if (!state_->order_tokens.empty()) {
    out << "ORDER : ";
    for (const std::string& tok : state_->order_tokens) out << tok;
    out << "\n";
  }
}

}  // namespace cytnx
