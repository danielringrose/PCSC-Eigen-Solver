#ifndef EIGENVALUESOLVER_RESULT_H
#define EIGENVALUESOLVER_RESULT_H

#include <Eigen/Dense>

enum class SolverMethod {Power, InverseShift, QR};

enum class SolverStatus {Converged, MaxIterations, Error};

struct Result {
    // Eigenvalues and Eigenvectors
    Eigen::VectorXcd eigval;
    Eigen::MatrixXcd eigvec;

    // Convergence data
    SolverStatus solver_status;
    int iteration_count;
    double tolerance;
    Eigen::VectorXd convergence_history;
    Eigen::VectorXd residual_history;

    // Chosen method
    SolverMethod solver_method;
};


#endif //EIGENVALUESOLVER_RESULT_H
