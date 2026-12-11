/**
 *  @file PowerMethod.hpp
 * @brief Declaration of the PowerMethod class.
 */

#ifndef EIGENVALUESOLVER_POWERMETHOD_HPP
#define EIGENVALUESOLVER_POWERMETHOD_HPP

#include <Eigen/Dense>
#include "Result.hpp"
#include "VectorIterationMethod.hpp"

template <typename MatrixType> class PowerMethod : public VectorIterationMethod<MatrixType>{
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;

    /**
     * @brief PowerMethod constructor.
     *
     * @param iter Maximum number of iterations, default 500.
     * @param tol Convergence criterion tolerance, default 1E-6.
     */
    PowerMethod(int iter = 500, double tol = 1E-6);
protected:

    /**
    * @brief Function @f$ f(A,v) @f$ applied at each iteration, @f$ A * b_k @f$ for the power method.
    *
    * @param A The working matrix.
    * @param b The current eigenvector guess.
    */
    Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) override;

    /**
         * @brief Identifies the utilized eigenvalue solver.
         *
         * @returns SolverMethod::PowerMethod
         */
    SolverMethod getMethod() override;
};


#endif //EIGENVALUESOLVER_POWERMETHOD_HPP
