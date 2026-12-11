/**
 * @file PowerMethod.cpp
 * @brief Implementation of the power iteration solver methods.
 */

#include "PowerMethod.hpp"
#include "Result.hpp"
#include <complex>
#include <Eigen/Dense>

template <typename MatrixType>
PowerMethod<MatrixType>::PowerMethod(int iter, double tol) : VectorIterationMethod<MatrixType>(iter, tol){};

template <typename MatrixType>
Eigen::VectorXcd PowerMethod<MatrixType>::recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) {
    return A*b;
}

template <typename MatrixType>
SolverMethod PowerMethod<MatrixType>::getMethod() {
    return SolverMethod::Power;
}

template class PowerMethod<std::complex<double>>;
template class PowerMethod<double>;