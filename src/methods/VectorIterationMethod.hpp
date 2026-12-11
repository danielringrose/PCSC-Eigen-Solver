/**
 * @file VectorIterationMethod.hpp
 * @brief Declaration of the VectorIterationMethod class.
 */

#ifndef EIGENVALUESOLVER_VECTORITERATIONMETHOD_H
#define EIGENVALUESOLVER_VECTORITERATIONMETHOD_H

#include "EigenSolver.hpp"
#include <complex>
#include <Eigen/Dense>
#include "Result.hpp"

template <typename MatrixType> class VectorIterationMethod : public EigenSolver<MatrixType> {
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;

    /**
     * @brief Constructs a vector-iteration-based solver object.
     *
     * @param iter The maximum number of iterations.
     * @param tol The convergence criterion tolerance.
     */
    VectorIterationMethod(int iter, double tol);

    /**
   * @brief The main algorithm used in vector-iteration eigenvalue solvers.
   *
   * Start with a randomized vector @f$ v_0 @f$. At step k+1, let @f$ v_{k+1} = f(A, v_k) / \|f(A, v_k)\| @f$.
   * @f$ v_k @f$ should eventually converge to an eigenvector determined by @f$ f @f$, the method-specific operation.
   * The associated eigenvalue can be calculated using the Rayleigh quotient:
   * @f$ \mu_k = \frac{v_k^* A v_k}{v_k^* v_k} @f$, where @f$ v^* @f$ is the conjugate transpose of @f$ v @f$.
   *
   * @param A The working matrix.
   * @throws std::runtime_error if @f$ \|f(A, v_k)\| @f$ is zero or near-zero, as normalizing entails dividing by (nearly) zero.
   * @return The result object summarizing the solution.
   */
    Result solve(const Matrix& A) override;
protected:

    /**
    * @brief Method-based operation on @f$ \mu @f$, required if any transformation were made to the matrix ahead of solving.
    *
    * @param mu An eigenvalue.
    * @return The desired eigenvalue for the working matrix.
    */
    virtual std::complex<double> convertEigenvalue(std::complex<double> mu_k);


    virtual Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) = 0;
};


#endif //EIGENVALUESOLVER_VECTORITERATIONMETHOD_H
