/**
 *  @file EigenSolver.hpp
 * @brief Declaration of the EigenSolver class.
 */

#ifndef EIGENVALUESOLVER_EIGENSOLVER_H
#define EIGENVALUESOLVER_EIGENSOLVER_H

#include <vector>
#include <complex>
#include <Eigen/Dense>
#include "Result.hpp"


template <typename MatrixType> class EigenSolver {
public:
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;

    /**
     * @brief Constructs an eigenvalue solver.
     *
     * @param iter Maximum number of iterations (must be > 0).
     * @param tol  Relative residual tolerance used to declare convergence (must be > 0).
     * @throws std::invalid_argument if iter or tol is not positive.
     * @returns the eigenvalue solver object.
     */
    EigenSolver(int iter, double tol);

    /**
     * @brief Eigenvalue solver destructor.
     */
    virtual ~EigenSolver();

    // Solve function, defined in children classes
    virtual Result solve(const Matrix& A) = 0;
protected:
    int max_iter;
    double tolerance;

    /**
     * @brief Ensures the inputted matrix is valid.
     *
     * @param A The working matrix.
     * @throws std::invalid_argument if the matrix is not square or if it is empty.
     */
    void squareCheck(const Matrix& A);

    /**
     * @brief Checks if the solution at the current step has converged.
     *
     * Uses relative residual criterion, @f$ \frac{r}{\max(\varepsilon^{2/3}, |\mu|)} @f$,
     * @f$ \varepsilon @f$ is machine precision, preventing stricter criteria when @f$ \mu @f$ converges to 0.
     * @param residual The residual at the current step, @f$ r = \|A v - \mu v\| @f$.
     * @param mu The guess of the eigenvalue at the current step.
     * @return true if the method has converged, i.e. the relative residual is below tolerance.
     *
     * @see R. B. Lehoucq, D. C. Sorensen, C. Yang, ARPACK Users' Guide: Solution of Large-Scale Eigenvalue Problems with Implicitly Restarted Arnoldi Methods, SIAM, 1998
     */
    bool convergeCheck(double residual, std::complex<double>);

    /**
     * @brief Creates a result object returning the state of the final solution.
     *
     * @param eig_val Vector of eigenvalues, size 1 if only one sought out.
     * @param eig_vec  Matrix of eigenvectors, just a vector if one eigenvalue desired.
     * @param solver_method Solver method used.
     * @param solver_status Whether the solution has converged or reached the maximum number of iterations.
     * @param iter Number of iterations that took place during calculation.
     * @param residuals Vector of residuals with one value for each iteration.
     * @returns the result object.
     */
    Result returnResult(
        const Eigen::VectorXcd& eig_val, const Eigen::MatrixXcd& eig_vec,
        SolverMethod solver_method, SolverStatus solver_status,
        int iter, const std::vector<double>& residuals
        );
    virtual SolverMethod getMethod() = 0;
};

#endif //EIGENVALUESOLVER_EIGENSOLVER_H