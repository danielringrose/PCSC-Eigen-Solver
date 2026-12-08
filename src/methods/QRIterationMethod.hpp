#ifndef EIGENVALUESOLVER_QRITERATIONMETHOD_H
#define EIGENVALUESOLVER_QRITERATIONMETHOD_H

#include "EigenSolver.hpp"
#include <complex>
#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType, typename VectorType> 
class QRIterationMethod : public EigenSolver<typename MatrixType::Scalar> {
public:
    using Scalar = typename MatrixType::Scalar;
    QRIterationMethod(int iter, double tol);
    Result solve(const MatrixType& A) override;
protected:
    virtual Scalar shift(const MatrixType& A) const = 0;
};

#endif //EIGENVALUESOLVER_QRITERATIONMETHOD_H
