#ifndef EIGENVALUESOLVER_POWERMETHOD_H
#define EIGENVALUESOLVER_POWERMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"
#include "VectorIterationMethod.hpp"

template <typename MatrixType> class PowerMethod : public VectorIterationMethod<MatrixType>{
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    PowerMethod(int iter = 500, double tol = 1E-6);
protected:
    Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) override;
    SolverMethod getMethod() override;
};


#endif //EIGENVALUESOLVER_POWERMETHOD_H
