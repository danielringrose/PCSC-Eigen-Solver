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
    // make sure tolerance and max iter are positive non zero as well, and non-null matrix, tolerance bigger than abs_rel

    Result result;
    result.solver_method = SolverMethod::Power;

    std::vector<double> res_vec;

    Eigen::VectorXcd b_k = Eigen::VectorXcd::Random(A.rows()).normalized();
    std::complex<double> mu_k;

    int iter = 0;
    double abs_rel = 1;
    const double EPSILON = std::numeric_limits<double>::epsilon();
    const double EPSILON23 = std::pow(EPSILON, 2.0/3.0);

    while (iter < max_iter) {
        Eigen::VectorXcd Ab_k = A*b_k;

        // Rayleigh quotient, b_k is already normalized: no need for b_k.dot(b_k)
        mu_k = b_k.dot(Ab_k);

        double res_k = (Ab_k - mu_k*b_k).norm();
        res_vec.push_back(res_k);
        abs_rel = res_k / std::max(EPSILON23, std::abs(mu_k));
        if (abs_rel < tolerance) break;

        if (Ab_k.norm() == 0) {
            throw std::runtime_error("Power method produced the zero vector, try again.");
        }
        iter += 1;
        b_k = Ab_k.normalized();
    }

    Eigen::VectorXcd eig_vec = b_k;
    std::complex<double> eig_val = mu_k;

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