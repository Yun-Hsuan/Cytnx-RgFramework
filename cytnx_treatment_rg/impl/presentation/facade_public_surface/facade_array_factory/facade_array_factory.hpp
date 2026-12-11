#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

UniTensor zeros(const std::vector<std::uint64_t>& shape,
                ssot::Dtype dtype = ssot::Dtype::Float64);
UniTensor ones(const std::vector<std::uint64_t>& shape,
               ssot::Dtype dtype = ssot::Dtype::Float64);
UniTensor eye(std::uint64_t n, ssot::Dtype dtype = ssot::Dtype::Float64);
UniTensor identity(std::uint64_t n, ssot::Dtype dtype = ssot::Dtype::Float64);
UniTensor arange(double start, double end, double step = 1.0,
                 ssot::Dtype dtype = ssot::Dtype::Float64);
UniTensor linspace(double start, double end, std::uint64_t count,
                   ssot::Dtype dtype = ssot::Dtype::Float64);

}  // namespace cytnx
