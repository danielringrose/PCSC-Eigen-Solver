#ifndef EIGENVALUESOLVER_QRMETHOD_H
#define EIGENVALUESOLVER_QRMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType, typename VectorType>
class QRMethod {
public: 
    Result solve(const MatrixType& A,
        const int max_iter);
    };

#endif
