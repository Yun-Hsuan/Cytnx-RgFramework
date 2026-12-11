#include "impl/presentation/facade_public_surface/facade_network_launch/_topo_network_parse_text/network_parse_text.hpp"
#include <algorithm>
#include <map>

namespace cytnx {
namespace network_parse {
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
    if (!remove_null || (part != delimiter && !part.empty())) out.push_back(part);
    last = next + delimiter.size();
  }
  std::string tail = in.substr(last);
  if (!remove_null || (tail != delimiter && !tail.empty())) out.push_back(tail);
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

std::vector<std::string> parse_tout(std::int64_t& tout_ibond, const std::string& line) {
  std::vector<std::string> labels;
  std::vector<std::string> parts = split(line, false, ";");
  if (parts.size() == 1) {
    std::vector<std::string> all = split(line, false, ",");
    const std::uint64_t rowrank = all.size() / 2;
    for (std::uint64_t i = 0; i < rowrank; ++i) {
      std::string item = strip(all[i]);
      if (item.empty()) throw error("Invalid labels for TOUT line.");
      labels.push_back(item);
    }
    tout_ibond = static_cast<std::int64_t>(labels.size());
    for (std::uint64_t i = rowrank; i < all.size(); ++i) {
      std::string item = strip(all[i]);
      if (item.empty()) throw error("Invalid labels for TOUT line.");
      labels.push_back(item);
    }
  } else if (parts.size() == 2) {
    std::vector<std::string> ket = split(parts[0], false, ",");
    if (ket.size() == 1 && ket[0].empty()) ket.clear();
    for (const std::string& raw : ket) {
      std::string item = strip(raw);
      if (item.empty()) throw error("Invalid labels for TOUT line.");
      labels.push_back(item);
    }
    tout_ibond = static_cast<std::int64_t>(labels.size());
    std::vector<std::string> bra = split(parts[1], false, ",");
    if (bra.size() == 1 && bra[0].empty()) bra.clear();
    for (const std::string& raw : bra) {
      std::string item = strip(raw);
      if (item.empty()) throw error("Invalid labels for TOUT line.");
      labels.push_back(item);
    }
  } else if (parts.size() > 2) {
    throw error("Invalid TOUT line.");
  }
  return labels;
}

std::vector<std::string> parse_tn(const std::string& line) {
  std::vector<std::string> labels;
  std::vector<std::string> all = split(line, false, ",");
  if (all.size() == 1 && all[0].empty()) all.clear();
  for (const std::string& raw : all) {
    std::string item = strip(raw);
    if (item.empty()) throw error("Invalid labels for TN line.");
    labels.push_back(item);
  }
  if (labels.empty()) throw error("Invalid TN line. no label present.");
  return labels;
}

std::vector<std::string> names_from_order(const std::vector<std::string>& tokens) {
  std::vector<std::string> names;
  for (const std::string& raw : tokens) {
    std::string tok = strip(raw);
    if (tok.empty()) continue;
    if (tok != "(" && tok != ")" && tok != ",") names.push_back(tok);
  }
  return names;
}

void check_tout(const Network::State& st) {
  std::map<std::string, int> counts;
  for (const auto& labels : st.label_arr) {
    for (const std::string& label : labels) counts[label] += 1;
  }
  std::vector<std::string> expected;
  for (const auto& item : counts) {
    if (item.second == 1) expected.push_back(item.first);
  }
  bool bad = expected.size() != st.tout_labels.size();
  std::size_t hit = 0;
  for (const std::string& label : expected) {
    if (std::find(st.tout_labels.begin(), st.tout_labels.end(), label) != st.tout_labels.end()) {
      ++hit;
    }
  }
  if (hit != expected.size()) bad = true;
  if (bad) throw error("The TOUT contains labels that does not match the declaration from TNs.");
}

void require_order_names(const Network::State& st, bool check_count, std::size_t expect) {
  std::vector<std::string> named = names_from_order(st.order_tokens);
  if (check_count && named.size() != expect) {
    throw error("order assigned but the tensors in ORDER do not match the input tensors.");
  }
  std::vector<std::string> remain = named;
  for (const std::string& name : st.names) {
    auto it = std::find(remain.begin(), remain.end(), name);
    if (it == remain.end()) throw error("TN defined but is not used in ORDER line.");
    remain.erase(it);
  }
  if (!remain.empty()) throw error("Following TNs appeared in ORDER line, but is not defined.");
}

}  // namespace

std::vector<std::string> parse_order(const std::string& line) {
  if (line.find_first_of("\t;\n:") != std::string::npos) {
    throw error("invalid ORDER line format.");
  }
  if (line.find_first_of("(),") == std::string::npos) {
    throw error("invalid ORDER line format.");
  }
  const auto left = std::count(line.begin(), line.end(), '(');
  const auto right = std::count(line.begin(), line.end(), ')');
  if (left != right) throw error("ORDER parentheses mismatch.");
  std::vector<std::string> tokens = findall(line, "(),");
  if (tokens.empty()) throw error("invalid ORDER line.");
  return tokens;
}

void clear_state(Network::State& st) {
  st.tensors.clear();
  st.name2pos.clear();
  st.names.clear();
  st.ibond_nums.clear();
  st.label_arr.clear();
  st.tout_labels.clear();
  st.tout_ibond = 0;
  st.order_tokens.clear();
  st.order_line.clear();
}

void parse_from_string(Network::State& st, const std::vector<std::string>& contents) {
  clear_state(st);
  st.network_type = k_network_regular;
  bool order_exists = false;
  for (std::size_t i = 0; i < contents.size(); ++i) {
    std::string line = strip(contents[i], "\n");
    line = strip(line);
    if (line.empty() || line[0] == '#') continue;
    line = split(line, true, "#")[0];
    if (line.find(':') == std::string::npos) throw error("invalid network description.");
    std::vector<std::string> parts = split(line, false, ":");
    if (parts.size() != 2) throw error("invalid line in network file.");
    std::string name = strip(parts[0]);
    std::string content = strip(parts[1]);
    if (name.empty()) throw error("invalid tensor name.");
    if (name.find_first_of(" ;,") != std::string::npos) throw error("invalid Tensor name.");
    if (name == "ORDER") {
      if (!content.empty()) {
        st.order_line = content;
        st.order_tokens = parse_order(content);
        order_exists = true;
      }
    } else if (name == "TOUT") {
      if (!content.empty()) st.tout_labels = parse_tout(st.tout_ibond, content);
    } else {
      if (st.name2pos.find(name) != st.name2pos.end()) {
        throw error("Cannot have duplicated tensor name in a network.");
      }
      if (name.find_first_of("\t;\n: ") != std::string::npos) throw error("invalid tensor name.");
      if (content.empty()) throw error("cannot have empty labels for input tensor.");
      st.names.push_back(name);
      st.name2pos[name] = st.names.size() - 1;
      st.label_arr.push_back(parse_tn(content));
      st.ibond_nums.push_back(static_cast<std::int64_t>(st.label_arr.back().size()));
    }
  }
  if (st.names.size() < 2) throw error("Should have at least 2 tensors defined.");
  st.tensors.assign(st.names.size(), UniTensor());
  if (order_exists) require_order_names(st, false, st.names.size());
  check_tout(st);
}

void parse_contract_plan(Network::State& st, const std::vector<UniTensor>& tensors,
                         const std::string& tout, const std::vector<std::string>& alias,
                         const std::string& contract_order) {
  st.network_type = k_network_regular;
  if (tensors.size() < 2) throw error("invalid network. Should have at least 2 tensors defined.");
  if (!contract_order.empty() && alias.empty()) {
    throw error("conraction_order need to be specify using alias name.");
  }
  if (!alias.empty() && tensors.size() != alias.size()) {
    throw error("alias of UniTensor need to be assigned for all utensors.");
  }
  clear_state(st);
  st.network_type = k_network_regular;
  bool order_exists = false;
  if (!contract_order.empty()) {
    st.order_tokens = parse_order(contract_order);
    st.order_line = contract_order;
    order_exists = true;
  }
  if (!tout.empty()) st.tout_labels = parse_tout(st.tout_ibond, tout);
  for (std::size_t i = 0; i < tensors.size(); ++i) {
    std::string name;
    if (!alias.empty()) name = alias[i];
    else if (!tensors[i].name().empty()) name = tensors[i].name() + "_usr";
    else name = "uname_T" + std::to_string(i);
    if (st.name2pos.find(name) != st.name2pos.end()) {
      throw error("Cannot have duplicated tensor name in a network.");
    }
    st.names.push_back(name);
    st.name2pos[name] = st.names.size() - 1;
    st.label_arr.push_back(tensors[i].labels());
    st.ibond_nums.push_back(static_cast<std::int64_t>(tensors[i].rowrank()));
  }
  st.tensors.assign(st.names.size(), UniTensor());
  if (order_exists) require_order_names(st, true, tensors.size());
  check_tout(st);
  for (std::size_t i = 0; i < tensors.size(); ++i) st.tensors[i] = tensors[i];
}

void parse_construct(Network::State& st, const std::vector<std::string>& alias,
                     const std::vector<std::vector<std::string>>& labels,
                     const std::vector<std::string>& outlabel, std::int64_t outrk,
                     const std::string& order) {
  clear_state(st);
  st.network_type = k_network_regular;
  if (alias.size() != labels.size()) throw error("alias and labels size mismatch.");
  for (std::size_t i = 0; i < alias.size(); ++i) {
    st.names.push_back(alias[i]);
    st.name2pos[alias[i]] = st.names.size() - 1;
    st.label_arr.push_back(labels[i]);
    st.ibond_nums.push_back(static_cast<std::int64_t>(labels[i].size()));
  }
  st.tout_labels = outlabel;
  st.tout_ibond = static_cast<std::int64_t>(outlabel.size()) - outrk;
  if (!order.empty()) {
    st.order_line = order;
    st.order_tokens = parse_order(order);
    require_order_names(st, false, st.names.size());
  }
  if (st.names.size() < 2) throw error("Should have at least 2 tensors defined.");
  st.tensors.assign(st.names.size(), UniTensor());
  std::map<std::string, int> counts;
  for (const auto& row : st.label_arr) {
    for (const std::string& label : row) counts[label] += 1;
  }
  std::vector<std::string> expected;
  for (const auto& item : counts) {
    if (item.second == 1) expected.push_back(item.first);
  }
  if (st.tout_labels.empty()) {
    st.tout_labels = expected;
    st.tout_ibond = static_cast<std::int64_t>(expected.size()) - outrk;
    if (st.tout_ibond < 0) st.tout_ibond = 0;
  } else {
    check_tout(st);
  }
}

}  // namespace network_parse
}  // namespace cytnx
