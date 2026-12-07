#include "InvPowerShiftMethod.hpp"
#include "Result.hpp"
#include <complex>
#include <Eigen/Dense>

template<typename MatrixType, typename ShiftType> Result InvPowerShiftMethod<MatrixType, ShiftType>::solve(
    const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic> &A,
    const ShiftType shift,
    const int max_iter,
    const double tolerance) {
    if (A.cols() != A.rows()) {
        throw std::invalid_argument("Matrix is not square, rows and columns do not match.");
    };
    // make sure tolerance and max iter are positive non zero as well, and non-null matrix, tolerance bigger than abs_rel

    using Scalar = std::common_type_t<MatrixType, ShiftType>;
    using Matrix = Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>;
    Matrix A_shift = A.template cast<Scalar>() - shift * Matrix::Identity(A.rows(), A.cols());
    Eigen::ColPivHouseholderQR<Matrix> lin_solve(A_shift);

    Eigen::VectorXcd b_k = Eigen::VectorXcd::Random(A.rows()).normalized();
    std::complex<double> mu_k;

    Result result;
    result.solver_method = SolverMethod::InverseShift;
    std::vector<double> res_vec;

    int iter = 0;
    const double EPSILON = std::numeric_limits<double>::epsilon();
    const double EPSILON23 = std::pow(EPSILON, 2.0/3.0);

    while (iter < max_iter) {
        Eigen::VectorXcd y = lin_solve.solve(b_k);

        // Rayleigh quotient, b_k is already normalized: no need for b_k.dot(b_k)
        mu_k = y.dot(b_k);

        double res_k = (y - mu_k*b_k).norm();
        res_vec.push_back(res_k);
        double abs_rel = res_k / std::max(EPSILON23, std::abs(mu_k));
        if (abs_rel < tolerance) break;

        iter += 1;
        b_k = y.normalized();
    }

    Eigen::VectorXcd eig_vec = b_k;
    std::complex<double> eig_val = 1.0/mu_k + shift;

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

template class InvPowerShiftMethod<std::complex<double>, std::complex<double>>;
template class InvPowerShiftMethod<std::complex<double>, double>;
template class InvPowerShiftMethod<double, std::complex<double>>;
template class InvPowerShiftMethod<double, double>;