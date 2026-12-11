/**
 * @file Result.hpp
 * @brief Solver output structure and the method/status enums.
 */

#ifndef EIGENVALUESOLVER_RESULT_H
#define EIGENVALUESOLVER_RESULT_H

#include <Eigen/Dense>
#include <vector>

/// Available eigenvalue solvers.
enum class SolverMethod {Power, InverseShift, QR};

/// Whether the solver converged or stopped at the iteration limit.
enum class SolverStatus {Converged, MaxIterations};

/**
 * @brief Result object with all every information of the solution.
 */
struct Result {
    /// Computed eigenvalue(s).
    Eigen::VectorXcd eig_val;
    /// Corresponding eigenvector(s).
    Eigen::MatrixXcd eig_vec;

    /// Converged or hit iteration limit.
    SolverStatus solver_status;
    /// Number of iterations performed.
    int iteration_count;
    /// Tolerance for convergence check.
    double tolerance;
    /// Residual at each iteration.
    std::vector<double> residual_history;

    /// Solver used.
    SolverMethod solver_method;
};

#endif //EIGENVALUESOLVER_RESULT_H