/**
 * @file EigenSolver.cpp
 * @brief Implementation of the eigenvalue solver methods.
 */

#include "EigenSolver.hpp"
#include <stdexcept>
#include <cmath>
#include <limits>
#include <algorithm>

template <typename MatrixType>
EigenSolver<MatrixType>::EigenSolver(int iter, double tol) {
    if (iter <= 0) {throw std::invalid_argument("Maximum number of iterations must be positive");}
    if (tol <= 0) {throw std::invalid_argument("Tolerance must be positive");}
    max_iter = iter;
    tolerance = tol;
};

template<typename MatrixType>
EigenSolver<MatrixType>::~EigenSolver() {}

template<typename MatrixType>
void EigenSolver<MatrixType>::squareCheck(const Matrix &A) {
    if (A.rows() != A.cols()) {throw std::invalid_argument("Matrix is not square.");}
    if (A.rows() == 0) {throw std::invalid_argument("Matrix is empty.");}
}

template<typename MatrixType>
bool EigenSolver<MatrixType>::convergeCheck(double residual, std::complex<double> mu) {
    double EPSILON23 = std::pow(std::numeric_limits<double>::epsilon(), 2.0/3.0);
    // machine limit allows not to divide by zero when calculating relative residual
    double abs_rel = residual / std::max(EPSILON23, std::abs(mu));
    return abs_rel < tolerance;
}

template<typename MatrixType>
Result EigenSolver<MatrixType>::returnResult(
    const Eigen::VectorXcd& eig_val, const Eigen::MatrixXcd& eig_vec,
    SolverMethod solver_method, SolverStatus solver_status,
    int iter, const std::vector<double>& residuals) {
        Result result;
        result.eig_val = eig_val;
        result.eig_vec = eig_vec;
        result.solver_method = solver_method;
        result.solver_status = solver_status;
        result.iteration_count = iter;
        result.tolerance = tolerance;
        result.residual_history = residuals;

        return result;
}

template class EigenSolver<std::complex<double>>;
template class EigenSolver<double>;