#ifndef EIGENVALUESOLVER_POWERMETHOD_H
#define EIGENVALUESOLVER_POWERMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType> class PowerMethod {
public:
    Result solve(
        const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>& A,
        int max_iter = 500,
        double tolerance = 1E-6
        );
};


#endif //EIGENVALUESOLVER_POWERMETHOD_H
