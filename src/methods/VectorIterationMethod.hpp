#ifndef EIGENVALUESOLVER_VECTORITERATIONMETHOD_H
#define EIGENVALUESOLVER_VECTORITERATIONMETHOD_H

#include "EigenSolver.hpp"
#include <complex>
#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType> class VectorIterationMethod : public EigenSolver<MatrixType> {
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    VectorIterationMethod(int iter, double tol);
    Result solve(const Matrix& A) override;
protected:
    virtual std::complex<double> convertEigenvalue(std::complex<double> mu_k);
    virtual Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) = 0;
};


#endif //EIGENVALUESOLVER_VECTORITERATIONMETHOD_H
