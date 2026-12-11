#include "impl/presentation/facade_public_surface/facade_gncon_launch/facade_gncon_launch.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <stack>
#include <utility>

namespace cytnx {

namespace {

std::string strip(const std::string& in, const std::string& key = " \t\r\n") {
  if (in.empty()) return in;
  const auto first = in.find_first_not_of(key);
  if (first == std::string::npos) return std::string();
  const auto last = in.find_last_not_of(key);
  return in.substr(first, last - first + 1);
}

std::vector<std::string> split(const std::string& in, bool remove_null, const std::string& delimiter) {
  std::vector<std::string> out;
  std::size_t last = 0;
  std::size_t next = 0;
  while ((next = in.find(delimiter, last)) != std::string::npos) {
    std::string part = in.substr(last, next - last);
    if (!remove_null || !part.empty()) out.push_back(part);
    last = next + delimiter.size();
  }
  std::string tail = in.substr(last);
  if (!remove_null || !tail.empty()) out.push_back(tail);
  return out;
}

std::vector<std::string> findall(const std::string& in, const std::string& tokens) {
  std::vector<std::string> out;
  if (in.empty()) return out;
  std::size_t pos = 0;
  std::size_t endpos = in.find_first_of(tokens, pos);
  if (endpos == std::string::npos) {
    out.push_back(in);
    return out;
  }
  std::string tmp = in.substr(pos, endpos - pos + 1);
  std::string op(1, tmp.back());
  tmp.pop_back();
  if (!tmp.empty()) out.push_back(tmp);
  out.push_back(op);
  pos = endpos + 1;
  while ((endpos = in.find_first_of(tokens, pos)) != std::string::npos) {
    tmp = in.substr(pos, endpos - pos + 1);
    op = std::string(1, tmp.back());
    tmp.pop_back();
    if (!tmp.empty()) out.push_back(tmp);
    out.push_back(op);
    pos = endpos + 1;
  }
  tmp = in.substr(pos);
  if (!tmp.empty()) out.push_back(tmp);
  return out;
}

std::vector<std::string> parse_order(const std::string& line) {
  if (line.find_first_of("\t;\n:") != std::string::npos) throw error("invalid ORDER line format.");
  if (line.find_first_of("(),") == std::string::npos) throw error("invalid ORDER line format.");
  if (std::count(line.begin(), line.end(), '(') != std::count(line.begin(), line.end(), ')')) {
    throw error("ORDER parentheses mismatch.");
  }
  std::vector<std::string> tokens = findall(line, "(),");
  if (tokens.empty()) throw error("invalid ORDER line.");
  return tokens;
}

void parse_task(const std::string& line, Gncon::State& st, int line_no) {
  std::vector<std::string> parts = split(line, false, "-");
  if (parts.size() != 2) throw error("invalid line in Gncon file.");
  for (int j = 0; j < 2; ++j) {
    parts[static_cast<std::size_t>(j)] = strip(parts[static_cast<std::size_t>(j)]);
    if (parts[static_cast<std::size_t>(j)].find(':') == std::string::npos) {
      throw error("invalid Gncon description.");
    }
    std::vector<std::string> task = split(parts[static_cast<std::size_t>(j)], false, ":");
    if (task.size() != 2) throw error("invalid line in Gncon file.");
    task[0] = strip(task[0]);
    task[1] = strip(task[1]);
    if (task[0].empty()) throw error("invalid tensor name.");
    if (st.name2pos.find(task[0]) == st.name2pos.end()) {
      st.names.push_back(task[0]);
      st.table.push_back({});
      st.name2pos[task[0]] = st.names.size() - 1;
    }
    st.table[st.name2pos[task[0]]].push_back({task[1], "/" + std::to_string(line_no)});
  }
}

void parse_tout(Gncon::State& st, const std::string& line) {
  std::vector<std::string> groups = split(line, false, ";");
  for (std::string group : groups) {
    group = strip(group);
    if (group.empty()) continue;
    std::vector<std::string> named = split(group, false, ":");
    if (named.size() != 2) throw error("Invalid TOUT line.");
    const std::string name = strip(named[0]);
    auto it = st.name2pos.find(name);
    if (it == st.name2pos.end()) throw error("TOUT names an unknown tensor.");
    std::vector<std::string> reps = split(named[1], false, ",");
    for (std::string rep : reps) {
      rep = strip(rep);
      std::vector<std::string> pair = split(rep, false, ">");
      if (pair.size() != 2) throw error("Invalid TOUT line.");
      const std::string from = strip(pair[0]);
      const std::string to = strip(pair[1]);
      st.table[it->second].push_back({from, to});
      st.tout_labels.push_back(to);
    }
  }
  st.tout_ibond = static_cast<std::int64_t>(st.tout_labels.size());
}

std::vector<std::string> names_from_order(const std::vector<std::string>& tokens) {
  std::vector<std::string> names;
  for (const std::string& raw : tokens) {
    std::string tok = strip(raw);
    if (tok.empty() || tok == "(" || tok == ")" || tok == ",") continue;
    names.push_back(tok);
  }
  return names;
}

struct Node {
  int left = -1;
  int right = -1;
  std::string name;
  UniTensor value;
};

std::vector<Node> build_default(const std::vector<std::string>& names) {
  if (names.size() < 2) throw error("Need at least 2 tensors for contraction.");
  std::vector<Node> nodes;
  int left = -1;
  for (std::size_t i = 0; i < names.size(); ++i) {
    Node leaf;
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

std::vector<Node> build_tokens(const Gncon::State& st, const std::vector<std::string>& tokens) {
  std::vector<Node> nodes;
  for (const std::string& name : st.names) {
    Node leaf;
    leaf.name = name;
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
    nodes.push_back(parent);
    stk.push(static_cast<int>(nodes.size() - 1));
  };
  for (const std::string& raw : tokens) {
    std::string tok = strip(raw);
    if (tok.empty()) continue;
    if (tok == "(") ops.push('(');
    else if (tok == ")") {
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
  return nodes;
}

UniTensor walk_contract(std::vector<Node>& nodes) {
  std::stack<int> stk;
  int cur = static_cast<int>(nodes.size() - 1);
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

std::string search_order(const Gncon::State& st) {
  if (st.tensors.size() < 2) throw error("need at least 2 nodes.");
  if (st.tensors.size() == 2) return "(" + st.names[0] + "," + st.names[1] + ")";
  std::string acc = st.names[0];
  for (std::size_t i = 1; i < st.names.size(); ++i) acc = "(" + acc + "," + st.names[i] + ")";
  return acc;
}

void clear_state(Gncon::State& st) {
  st.name2pos.clear();
  st.names.clear();
  st.ibond_nums.clear();
  st.label_arr.clear();
  st.tout_labels.clear();
  st.tout_ibond = 0;
  st.order_tokens.clear();
  st.table.clear();
  st.tensors.clear();
}

}  // namespace

Gncon::Gncon() : state_(std::make_shared<State>()) {}
Gncon::Gncon(const Gncon& rhs) : state_(rhs.state_) {}
Gncon& Gncon::operator=(const Gncon& rhs) {
  state_ = rhs.state_;
  return *this;
}
Gncon::Gncon(const std::string& fname, int gncon_type) : state_(std::make_shared<State>()) {
  from_file(fname, gncon_type);
}

void Gncon::require_regular() const {
  if (!state_ || state_->gncon_type != k_gncon_regular) {
    throw error("call from uninitialized Gncon.");
  }
}

void Gncon::from_file(const std::string& fname, int gncon_type) {
  if (gncon_type != k_gncon_regular) {
    throw error("[Developing] currently only support regular type Gncon.");
  }
  std::ifstream in(fname);
  if (!in.is_open()) throw error("Error in opening Gncon file.");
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
      throw error("Gncon file exceed the maxinum allowed lines, MAXLINES=1024");
    }
  }
  from_string(contents, gncon_type);
  state_->filename = fname;
}

void Gncon::from_string(const std::vector<std::string>& contents, int gncon_type) {
  if (gncon_type != k_gncon_regular) {
    throw error("[Developing] currently only support regular type Gncon.");
  }
  if (!state_) state_ = std::make_shared<State>();
  if (state_.use_count() > 1) state_ = std::make_shared<State>(*state_);
  clear_state(*state_);
  state_->gncon_type = k_gncon_regular;
  bool order_exists = false;
  for (std::size_t i = 0; i < contents.size(); ++i) {
    std::string line = strip(contents[i], "\n");
    line = strip(line);
    if (line.empty() || line[0] == '#') continue;
    line = split(line, true, "#")[0];
    line = strip(line);
    if (line.find('-') == std::string::npos) {
      std::vector<std::string> parts = split(line, false, ":");
      if (parts.size() < 2) throw error("invalid line in Gncon file.");
      const std::string command = strip(parts[0]);
      std::string content = strip(parts[1]);
      for (std::size_t p = 2; p < parts.size(); ++p) content += ":" + parts[p];
      if (command == "ORDER") {
        if (!content.empty()) {
          state_->order_tokens = parse_order(content);
          order_exists = true;
        }
      } else if (command == "TOUT") {
        if (!content.empty()) parse_tout(*state_, content);
      } else {
        throw error("invalid line in Gncon file.");
      }
    } else {
      parse_task(line, *state_, static_cast<int>(i));
    }
  }
  if (state_->names.size() < 2) throw error("Should have at least 2 tensors defined.");
  state_->label_arr.assign(state_->names.size(), {});
  state_->tensors.assign(state_->names.size(), UniTensor());
  state_->ibond_nums.assign(state_->names.size(), 0);
  if (order_exists) {
    std::vector<std::string> named = names_from_order(state_->order_tokens);
    std::vector<std::string> remain = named;
    for (const std::string& name : state_->names) {
      auto it = std::find(remain.begin(), remain.end(), name);
      if (it == remain.end()) throw error("TN defined but is not used in ORDER line.");
      remain.erase(it);
    }
    if (!remain.empty()) throw error("Following TNs appeared in ORDER line, but is not defined.");
  }
}

Gncon Gncon::contract(const std::vector<UniTensor>& tensors, const std::string& tout,
                      const std::vector<std::string>& alias, const std::string& contract_order) {
  Gncon out;
  out.state_->gncon_type = k_gncon_regular;
  out.contract_plan(tensors, tout, alias, contract_order);
  return out;
}

void Gncon::contract_plan(const std::vector<UniTensor>&, const std::string&,
                          const std::vector<std::string>&, const std::string&) {
  if (!state_) state_ = std::make_shared<State>();
  state_->gncon_type = k_gncon_regular;
  state_->tensors.assign(state_->names.size(), UniTensor());
}

void Gncon::put_uni_tensor(std::uint64_t idx, const UniTensor& tensor) {
  require_regular();
  if (idx >= state_->tensors.size()) throw error("index out of range.");
  state_->tensors[idx] = tensor;
  state_->label_arr[idx] = tensor.labels();
  state_->ibond_nums[idx] = static_cast<std::int64_t>(tensor.rowrank());
  if (idx >= state_->table.size()) return;
  for (const auto& item : state_->table[idx]) {
    const std::int64_t at = tensor.get_index(item.first);
    if (at < 0 || static_cast<std::size_t>(at) >= state_->label_arr[idx].size()) {
      throw error("Gncon leg name is absent.");
    }
    state_->label_arr[idx][static_cast<std::size_t>(at)] = item.second;
  }
}

void Gncon::put_uni_tensor(const std::string& name, const UniTensor& tensor) {
  require_regular();
  auto it = state_->name2pos.find(name);
  if (it == state_->name2pos.end()) throw error("Cannot find the tensor name in current Gncon.");
  put_uni_tensor(it->second, tensor);
}

void Gncon::put_uni_tensors(const std::vector<std::string>& names,
                            const std::vector<UniTensor>& tensors) {
  if (names.size() != tensors.size()) {
    throw error("total number of names does not match number of input UniTensors.");
  }
  for (std::size_t i = 0; i < names.size(); ++i) put_uni_tensor(names[i], tensors[i]);
}

std::string Gncon::get_optimal_order(int gncon_type) {
  if (gncon_type != k_gncon_regular) {
    throw error("[Developing] currently only support regular type Gncon.");
  }
  require_regular();
  return search_order(*state_);
}

UniTensor Gncon::launch(bool optimal, const std::string& contract_order, int gncon_type) {
  if (gncon_type != k_gncon_regular) {
    throw error("[Developing] currently only support regular type Gncon.");
  }
  require_regular();
  if (state_->tensors.empty()) throw error("Cannot launch an un-initialize Gncon.");
  if (state_->tensors.size() < 2) throw error("Gncon should contain >=2 tensors.");
  if (optimal && !contract_order.empty()) {
    throw error("Cannot launch with optimal=True and given contract_order.");
  }
  for (std::size_t i = 0; i < state_->tensors.size(); ++i) {
    if (state_->tensors[i].is_void()) throw error("tensor is not set.");
  }
  std::vector<std::string> tokens = state_->order_tokens;
  if (tokens.empty()) {
    if (optimal) tokens = parse_order(get_optimal_order());
    else if (!contract_order.empty()) tokens = parse_order(contract_order);
  }
  std::vector<Node> nodes = tokens.empty() ? build_default(state_->names) : build_tokens(*state_, tokens);
  for (std::size_t i = 0; i < state_->tensors.size(); ++i) {
    nodes[i].value = state_->tensors[i].relabel(state_->label_arr[i]);
  }
  UniTensor out = walk_contract(nodes);
  if (!state_->tout_labels.empty()) {
    bool present = true;
    const auto labels = out.labels();
    for (const std::string& label : state_->tout_labels) {
      if (std::find(labels.begin(), labels.end(), label) == labels.end()) present = false;
    }
    if (present) out.permute_(state_->tout_labels, state_->tout_ibond);
  }
  return out;
}

void Gncon::clear() {
  if (!state_) state_ = std::make_shared<State>();
  clear_state(*state_);
}

Gncon Gncon::clone() const {
  Gncon out;
  out.state_ = std::make_shared<State>(*state_);
  return out;
}

void Gncon::print_net() const {
  std::cout << "==== Gncon ====\n";
  if (!state_ || state_->tensors.empty()) {
    std::cout << "      Empty      \n";
    return;
  }
  for (std::size_t i = 0; i < state_->tensors.size(); ++i) {
    std::cout << "[" << (state_->tensors[i].is_void() ? "x" : "o") << "] " << state_->names[i]
              << " : ";
    if (i < state_->label_arr.size()) {
      for (const std::string& label : state_->label_arr[i]) std::cout << label << " ";
    }
    std::cout << "\n";
  }
  std::cout << "=================\n";
}

void Gncon::save_file(const std::string& fname) const {
  require_regular();
  if (state_->label_arr.empty()) throw error("Cannot save empty Gncon to Gncon file!");
  std::ofstream out(fname + ".net", std::ios::out | std::ios::trunc);
  if (!out.is_open()) throw error("Cannot open/create Gncon file.");
  for (std::size_t i = 0; i < state_->label_arr.size(); ++i) {
    out << state_->names[i] << " : ";
    for (std::size_t j = 0; j < state_->label_arr[i].size(); ++j) {
      out << state_->label_arr[i][j];
      if (j + 1 != state_->label_arr[i].size()) out << ",";
    }
    out << "\n";
  }
  out << "TOUT : ";
  for (const std::string& label : state_->tout_labels) out << label << ",";
  out << "\n";
  if (!state_->order_tokens.empty()) {
    out << "ORDER : ";
    for (const std::string& tok : state_->order_tokens) out << tok;
    out << "\n";
  }
}

}  // namespace cytnx
