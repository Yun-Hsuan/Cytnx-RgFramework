#include "impl/presentation/facade_public_surface/facade_unitensor_store/facade_unitensor_store.hpp"
#include <iostream>

namespace cytnx {

void UniTensor::save(const std::string&) const {
  throw error("save stays a named gap until @P_persistence exists.");
}

void UniTensor::to_file(const std::string&) const {
  throw error("to_file stays a named gap until @P_persistence exists.");
}

UniTensor UniTensor::load(const std::string&) {
  throw error("load stays a named gap until @P_persistence exists.");
}

UniTensor UniTensor::from_file(const std::string&) {
  throw error("from_file stays a named gap until @P_persistence exists.");
}

void UniTensor::save_stream() const {
  throw error("save_stream stays a named gap until @P_persistence exists.");
}

UniTensor UniTensor::load_stream() {
  throw error("load_stream stays a named gap until @P_persistence exists.");
}

void* UniTensor::gpu_ptr() {
  throw error("gpu_ptr stays a named gap while Device is CPU only.");
}

void* UniTensor::gpu_ptr_as() {
  throw error("gpu_ptr_as stays a named gap while Device is CPU only.");
}

void UniTensor::print_diagram() const {
  require_init();
  std::cout << "UniTensor diagram rank " << rank() << "\n";
}

void UniTensor::print_blocks() const {
  require_init();
  std::cout << "UniTensor blocks " << n_blocks() << "\n";
}

void UniTensor::print_block(std::uint64_t index) const {
  require_init();
  std::cout << "UniTensor block " << index << "\n";
}

}  // namespace cytnx
