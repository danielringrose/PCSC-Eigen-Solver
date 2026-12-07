#ifndef EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H
#define EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType, typename ShiftType> class InvPowerShiftMethod {
public:
    Result solve(
        const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>& A,
        ShiftType shift,
        int max_iter = 500,
        double tolerance = 1E-6
        );
};


#endif //EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H
