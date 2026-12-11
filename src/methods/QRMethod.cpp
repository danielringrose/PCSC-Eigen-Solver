/**
 * @file QRMethod.cpp
 * @brief Implementation of the unshifted QR solver class methods.
 */
#include <Eigen/Dense>
#include "Result.hpp"
#include "QRMethod.hpp"

template <typename MatrixType, typename VectorType>
QRMethod<MatrixType, VectorType>::QRMethod(int iter, double tol) : QRIterationMethod<MatrixType,VectorType>(iter, tol){};

// Unshifted QR: shift is always zero.
template <typename MatrixType, typename VectorType>
typename MatrixType::Scalar QRMethod<MatrixType,VectorType>::shift(const MatrixType&) const{
    return {};
}

template <typename MatrixType,typename VectorType>
SolverMethod QRMethod<MatrixType, VectorType>::getMethod() {
    return SolverMethod::QR;
}

template class QRMethod<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRMethod<Eigen::MatrixXcd, Eigen::VectorXcd>;
