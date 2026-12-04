#include "PowerMethod.hpp"
#include "Result.hpp"
#include <complex>
#include <Eigen/Dense>

template <typename MatrixType> Result PowerMethod<MatrixType>::solve(
    const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>& A,
    const int max_iter,
    const double tolerance
    ) {
    if (A.cols() != A.rows()) {
        throw std::invalid_argument("Matrix is not square, rows and columns do not match.");
    };
    // make sure tolerance and max iter are positive non zero as well, and non-null matrix

    Result result;
    result.solver_method = SolverMethod::Power;

    std::vector<double> res_vec;

    Eigen::VectorXcd b_k = Eigen::VectorXcd::Random(A.rows()).normalized();

    int iter = 0;
    double abs_rel = 1;

    while (iter < max_iter && abs_rel > tolerance) {
        Eigen::VectorXcd b_k1 = A * b_k;

        if (b_k1.norm() == 0) {
            throw std::runtime_error("Power method produced the zero vector, try again.");
        }

        b_k = b_k1.normalized();
        std::complex<double> mu_k = b_k.dot(A * b_k) / b_k.dot(b_k);
        double res_k = (A*b_k - mu_k*b_k).norm();
        res_vec.push_back(res_k);

        // formula to revisit
        abs_rel = res_k / std::max(1.0, std::abs(mu_k));
        iter += 1;
    }

    Eigen::VectorXcd eig_vec = b_k;
    std::complex<double> eig_val = eig_vec.dot(A * eig_vec) / eig_vec.dot(eig_vec);

    result.eig_val.resize(1);
    result.eig_val(0) = eig_val;
    result.eig_vec = eig_vec;
    if (iter == max_iter) {
        result.solver_status = SolverStatus::MaxIterations;
    } else {
        result.solver_status = SolverStatus::Converged;
    }
    result.iteration_count = iter;
    result.tolerance = tolerance;
    result.residual_history = res_vec;
    return result;
    }


template class PowerMethod<std::complex<double>>;
template class PowerMethod<double>;

// using Scalar = T;
// using Vector = std::variant<Eigen::VectorXcd, Eigen::VectorXd>;
// using Matrix = std::variant<Eigen::MatrixXcd, Eigen::MatrixXd>;