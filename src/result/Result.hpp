#ifndef EIGENVALUESOLVER_RESULT_H
#define EIGENVALUESOLVER_RESULT_H

#include <Eigen/Dense>

enum class SolverMethod {Power, InverseShift, QR};

enum class SolverStatus {Converged, MaxIterations};

struct Result {
    // Eigenvalues and Eigenvectors
    Eigen::VectorXcd eig_val;
    Eigen::MatrixXcd eig_vec;

    // Convergence data
    SolverStatus solver_status;
    int iteration_count;
    double tolerance;
    std::vector<double> residual_history;

    // Chosen method
    SolverMethod solver_method;
};


#endif //EIGENVALUESOLVER_RESULT_H
