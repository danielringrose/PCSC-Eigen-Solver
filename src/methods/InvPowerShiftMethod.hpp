/**
 * @file InvPowerShiftMethod.hpp
 * @brief Declaration of the InvPowerShiftMethod class.
 */

#ifndef EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H
#define EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H

#include <Eigen/Dense>
#include <complex>
#include <type_traits>
#include "Result.hpp"
#include "VectorIterationMethod.hpp"

/**
 * @brief Inverse power method with shift: converges to the eigenvalue closest to the shift @f$ \sigma @f$.
 */
template <typename MatrixType, typename ShiftType> class InvPowerShiftMethod : public VectorIterationMethod<MatrixType> {
public:
    using Scalar = std::common_type_t<MatrixType, ShiftType>;
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    using MatrixScalar = Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>;

    /**
     * @brief InvPowerShiftMethod constructor.
     *
     * @param shift The shift @f$ \sigma @f$; the method finds the eigenvalue closest to it.
     * @param iter Maximum number of iterations, default 500.
     * @param tol Convergence criterion tolerance, default 1E-6.
     */
    InvPowerShiftMethod(ShiftType shift, int iter = 500, double tol = 1E-6);

    /**
     * @brief Factorizes @f$ A - \sigma I @f$ once, then runs the vector iteration.
     *
     * @param A The working matrix.
     * @return The result object summarizing the solution.
     * @throws std::invalid_argument if @f$ A - \sigma I @f$ is singular, i.e. the shift is already an eigenvalue.
     */
    Result solve(const Matrix& A) override;

protected:
    /**
     * @brief Converts the eigenvalue of @f$ (A - \sigma I)^{-1} @f$ back to an eigenvalue of @f$ A @f$.
     *
     * @param mu_k Rayleigh quotient estimate for @f$ (A - \sigma I)^{-1} @f$.
     * @return @f$ \lambda_k = 1/\mu_k + \sigma @f$.
     */
    std::complex<double> convertEigenvalue(std::complex<double> mu_k) override;

    /**
     * @brief Function @f$ f(A,v) @f$ applied at each iteration, @f$ (A - \sigma I)^{-1} b_k @f$ for the inverse power method.
     *
     * Solves @f$ (A - \sigma I) x = b_k @f$ with the precomputed factorization.
     *
     * @param A The working matrix (unused, the factorization is stored).
     * @param b The current eigenvector guess.
     * @return The solution @f$ x @f$.
     */
    Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) override;

    /**
     * @brief Identifies the utilized eigenvalue solver.
     *
     * @return SolverMethod::InverseShift
     */
    SolverMethod getMethod() override;

private:
    /// The shift @f$ \sigma @f$.
    ShiftType matrix_shift;

    /**
     * @brief Builds the shifted matrix @f$ A - \sigma I @f$.
     *
     * @param A The working matrix.
     * @return @f$ A - \sigma I @f$, in the common scalar type of the matrix and the shift.
     */
    MatrixScalar shiftMatrix(const Matrix& A);

    /// QR factorization of @f$ A - \sigma I @f$, reused at every iteration.
    Eigen::ColPivHouseholderQR<MatrixScalar> lin_solver;

    /**
     * @brief Factorizes the shifted matrix for the linear solves.
     *
     * @param A_shifted The shifted matrix @f$ A - \sigma I @f$.
     * @throws std::invalid_argument if @f$ A - \sigma I @f$ is singular.
     */
    void generateSolver(const MatrixScalar& A_shifted);
};

#endif //EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H