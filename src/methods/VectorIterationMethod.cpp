/**
 * @file VectorIterationMethod.cpp
 * @brief Implementation of the common while loop used by the vector-iteration solvers.
 */

#include "VectorIterationMethod.hpp"
#include <Eigen/Dense>
#include <vector>
#include <stdexcept>

template<typename MatrixType>
VectorIterationMethod<MatrixType>::VectorIterationMethod(int iter, double tol) : EigenSolver<MatrixType>(iter, tol){}

template <typename MatrixType>
Result VectorIterationMethod<MatrixType>::solve(const Matrix& A) {
    this->squareCheck(A);

    Eigen::VectorXcd b_k = Eigen::VectorXcd::Random(A.rows()).normalized();
    std::complex<double> mu_k;
    std::vector<double> res_vec;

    int iter = 0;
    bool converged = false;

    while (iter < this->max_iter) {
        Eigen::VectorXcd y = this->recurrenceOperation(A, b_k);
        mu_k = b_k.dot(y);

        double res_k = (y - mu_k*b_k).norm();
        res_vec.push_back(res_k);
        converged = this->convergeCheck(res_k, mu_k);
        if (converged) {break;}

        if (y.norm() == 0) {
            throw std::runtime_error("Iteration produced the zero vector, try again.");
        }
        iter += 1;
        b_k = y.normalized();
    }

    Eigen::VectorXcd eig_val(1);
    eig_val(0) = convertEigenvalue(mu_k);
    SolverStatus solver_status;
    if (converged) {solver_status = SolverStatus::Converged;}
    else {solver_status = SolverStatus::MaxIterations;}

    Result result = this->returnResult(
        eig_val, b_k, this->getMethod(), solver_status, iter, res_vec
        );
    return result;
};

template <typename MatrixType>
std::complex<double> VectorIterationMethod<MatrixType>::convertEigenvalue(std::complex<double> mu) {
    return mu;
}

template class VectorIterationMethod<std::complex<double>>;
template class VectorIterationMethod<double>;