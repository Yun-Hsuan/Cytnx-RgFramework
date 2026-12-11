#pragma once
#include "impl/presentation/facade_public_surface/facade_unitensor_shell/facade_unitensor_shell.hpp"

namespace cytnx {

UniTensor operator%(const UniTensor& left, const UniTensor& right);
UniTensor operator==(const UniTensor& left, const UniTensor& right);
UniTensor operator+(const UniTensor& left, const Scalar& right);
UniTensor operator+(const Scalar& left, const UniTensor& right);
UniTensor operator-(const UniTensor& left, const Scalar& right);
UniTensor operator-(const Scalar& left, const UniTensor& right);
UniTensor operator*(const UniTensor& left, const Scalar& right);
UniTensor operator*(const Scalar& left, const UniTensor& right);
UniTensor operator/(const UniTensor& left, const Scalar& right);
UniTensor operator/(const Scalar& left, const UniTensor& right);
UniTensor operator+(const UniTensor& left, double right);
UniTensor operator+(double left, const UniTensor& right);
UniTensor operator-(const UniTensor& left, double right);
UniTensor operator-(double left, const UniTensor& right);
UniTensor operator*(const UniTensor& left, double right);
UniTensor operator*(double left, const UniTensor& right);
UniTensor operator/(const UniTensor& left, double right);
UniTensor operator/(double left, const UniTensor& right);

namespace linalg {

UniTensor add(const UniTensor& left, const UniTensor& right);
UniTensor add(const UniTensor& left, const Scalar& right);
UniTensor add(const Scalar& left, const UniTensor& right);
UniTensor add(const UniTensor& left, double right);
UniTensor add(double left, const UniTensor& right);
UniTensor sub(const UniTensor& left, const UniTensor& right);
UniTensor sub(const UniTensor& left, const Scalar& right);
UniTensor sub(const Scalar& left, const UniTensor& right);
UniTensor sub(const UniTensor& left, double right);
UniTensor sub(double left, const UniTensor& right);
UniTensor mul(const UniTensor& left, const UniTensor& right);
UniTensor mul(const UniTensor& left, const Scalar& right);
UniTensor mul(const Scalar& left, const UniTensor& right);
UniTensor mul(const UniTensor& left, double right);
UniTensor mul(double left, const UniTensor& right);
UniTensor div(const UniTensor& left, const UniTensor& right);
UniTensor div(const UniTensor& left, const Scalar& right);
UniTensor div(const Scalar& left, const UniTensor& right);
UniTensor div(const UniTensor& left, double right);
UniTensor div(double left, const UniTensor& right);
UniTensor mod(const UniTensor& left, const UniTensor& right);
UniTensor mod(const UniTensor& left, const Scalar& right);
UniTensor mod(const Scalar& left, const UniTensor& right);
UniTensor cpr(const UniTensor& left, const UniTensor& right);
UniTensor cpr(const UniTensor& left, const Scalar& right);
UniTensor cpr(const Scalar& left, const UniTensor& right);
void i_add(UniTensor& left, const UniTensor& right);
void i_add(UniTensor& left, const Scalar& right);
void i_sub(UniTensor& left, const UniTensor& right);
void i_sub(UniTensor& left, const Scalar& right);
void i_mul(UniTensor& left, const UniTensor& right);
void i_mul(UniTensor& left, const Scalar& right);
void i_div(UniTensor& left, const UniTensor& right);
void i_div(UniTensor& left, const Scalar& right);

}  // namespace linalg
}  // namespace cytnx
