#ifndef EIGENVALUESOLVER_QRMETHOD_H
#define EIGENVALUESOLVER_QRMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"
#include "QRIterationMethod.hpp"

template <typename MatrixType, typename VectorType>
class QRMethod : public QRIterationMethod<MatrixType, VectorType> {
public: 
QRMethod(int iter = 500, double tol = 1E-6);
    
protected:
    using Scalar = typename MatrixType::Scalar;
    Scalar shift(const MatrixType& A) const override;
    SolverMethod getMethod() override;
};
#endif //EIGENVALUESOLVER_QRMETHOD_H