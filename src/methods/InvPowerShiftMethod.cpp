/**
 * @file InvPowerShiftMethod.cpp
 * @brief Implementation of the inverse power iteration with shift solver methods.
 */

#include "InvPowerShiftMethod.hpp"
#include "Result.hpp"
#include "VectorIterationMethod.hpp"
#include <complex>
#include <stdexcept>
#include <Eigen/Dense>

template <typename MatrixType, typename ShiftType>
InvPowerShiftMethod<MatrixType, ShiftType>::InvPowerShiftMethod(ShiftType shift, int iter, double tol) : VectorIterationMethod<MatrixType>(iter, tol) {
    matrix_shift = shift;
}

template <typename MatrixType, typename ShiftType>
Result InvPowerShiftMethod<MatrixType, ShiftType>::solve(const Matrix& A) {
    // Factorize once here so each iteration is only a triangular solve.
    this->generateSolver(shiftMatrix(A));
    return VectorIterationMethod<MatrixType>::solve(A);
}

template<typename MatrixType, typename ShiftType>
std::complex<double> InvPowerShiftMethod<MatrixType, ShiftType>::convertEigenvalue(std::complex<double> mu_k) {
    return 1.0/mu_k + matrix_shift;
}

template <typename MatrixType, typename ShiftType>
Eigen::VectorXcd InvPowerShiftMethod<MatrixType, ShiftType>::recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) {
    return lin_solver.solve(b);
}

template <typename MatrixType, typename ShiftType>
SolverMethod InvPowerShiftMethod<MatrixType, ShiftType>::getMethod() {
    return SolverMethod::InverseShift;
}

template<typename MatrixType, typename ShiftType>
typename InvPowerShiftMethod<MatrixType, ShiftType>::MatrixScalar
InvPowerShiftMethod<MatrixType, ShiftType>::shiftMatrix(const Matrix &A) {
    this->squareCheck(A);
    // Cast to the common type so a real matrix with a complex shift stays complex.
    return A.template cast<Scalar>() - matrix_shift * MatrixScalar::Identity(A.rows(), A.cols());
}

template<typename MatrixType, typename ShiftType>
void InvPowerShiftMethod<MatrixType, ShiftType>::generateSolver(const MatrixScalar& A_shifted) {
    lin_solver.compute(A_shifted);
    if (!lin_solver.isInvertible()) {throw std::invalid_argument("Inputted shift is already an eigenvalue.");}
}

template class InvPowerShiftMethod<std::complex<double>, std::complex<double>>;
template class InvPowerShiftMethod<std::complex<double>, double>;
template class InvPowerShiftMethod<double, std::complex<double>>;
template class InvPowerShiftMethod<double, double>;