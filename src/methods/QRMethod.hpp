#ifndef EIGENVALUESOLVER_QRMETHOD_H
#define EIGENVALUESOLVER_QRMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"

template <typename Matrix, typename Vector>
class QRMethod {
public: 
    Result solve(const Matrix& A,
        const int max_iter);
    };

#endif
