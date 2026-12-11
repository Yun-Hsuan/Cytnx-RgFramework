#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "impl/presentation/facade_public_surface/facade_network_launch/facade_network_launch.hpp"

namespace cytnx {
namespace network_parse {

std::vector<std::string> parse_order(const std::string& line);
void clear_state(Network::State& st);
void parse_from_string(Network::State& st, const std::vector<std::string>& contents);
void parse_contract_plan(Network::State& st, const std::vector<UniTensor>& tensors,
                         const std::string& tout, const std::vector<std::string>& alias,
                         const std::string& contract_order);
void parse_construct(Network::State& st, const std::vector<std::string>& alias,
                     const std::vector<std::vector<std::string>>& labels,
                     const std::vector<std::string>& outlabel, std::int64_t outrk,
                     const std::string& order);

}  // namespace network_parse
}  // namespace cytnx
