#ifndef EIGENVALUESOLVER_EIGENSOLVER_H
#define EIGENVALUESOLVER_EIGENSOLVER_H

#include <vector>
#include <complex>
#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType> class EigenSolver {
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    EigenSolver(int iter, double tol);
    virtual ~EigenSolver();
    virtual Result solve(const Matrix& A) = 0;
protected:
    int max_iter;
    double tolerance;
    void squareCheck(const Matrix& A);
    bool convergeCheck(double residual, std::complex<double>);
    Result returnResult(
        const Eigen::VectorXcd& eig_val, const Eigen::MatrixXcd& eig_vec,
        SolverMethod solver_method, SolverStatus solver_status,
        int iter, const std::vector<double>& residuals
        );
    virtual SolverMethod getMethod() = 0;
};

#endif //EIGENVALUESOLVER_EIGENSOLVER_H