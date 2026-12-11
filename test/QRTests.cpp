#include <gtest/gtest.h>
#include <algorithm>
#include <Eigen/Dense>
#include <complex>
#include <limits>
#include <stdexcept>

#include "QRMethod.hpp"

using cd = std::complex<double>;

static double maxMatchingError(const Eigen::VectorXcd& computed, const Eigen::VectorXcd& expected) {
    double worst = 0.0;
    for (Eigen::Index i = 0; i < expected.size(); ++i) {
        double best = std::numeric_limits<double>::infinity();
        for (Eigen::Index j = 0; j < computed.size(); ++j) {
            best = std::min(best, std::abs(computed(j) - expected(i)));
        }
        worst = std::max(worst, best);
    }
    return worst;
}

TEST(QRMethodTest, ComputesEigenvaluesOfRealMatrix) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    const Result result = method.solve(A);

    ASSERT_EQ(result.eig_val.size(), 2);
    ASSERT_EQ(result.solver_status, SolverStatus::Converged);

    const double direct_error =
        std::abs(result.eig_val(0) - std::complex<double>(2.0, 0.0)) +
        std::abs(result.eig_val(1) - std::complex<double>(3.0, 0.0));
    const double reverse_error =
        std::abs(result.eig_val(0) - std::complex<double>(3.0, 0.0)) +
        std::abs(result.eig_val(1) - std::complex<double>(2.0, 0.0));

    EXPECT_NEAR(std::min(direct_error, reverse_error), 0.0, 1e-8);
}

TEST(QRMethodTest, MatchesEigenOnSymmetric4x4) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(1000, 1e-12);

    Eigen::MatrixXd A(4, 4);
    A << 4, 1, 0, 0,
         1, 3, 1, 0,
         0, 1, 2, 1,
         0, 0, 1, 1;

    Eigen::SelfAdjointEigenSolver<Eigen::MatrixXd> ref(A);

    const Result result = method.solve(A);

    ASSERT_EQ(result.solver_status, SolverStatus::Converged);
    ASSERT_EQ(result.eig_val.size(), 4);
    EXPECT_LT(maxMatchingError(result.eig_val, ref.eigenvalues().cast<cd>()), 1e-8);
}

TEST(QRMethodTest, MatchesEigenOnComplexMatrix) {
    QRMethod<Eigen::MatrixXcd, Eigen::VectorXcd> method(1000, 1e-12);

    Eigen::MatrixXcd A(3, 3);
    A << cd(4, 1),  cd(1, 0),  cd(0, 1),
         cd(1, -1), cd(2, 0),  cd(1, 0),
         cd(0, 0),  cd(1, 1),  cd(-1, 2);

    Eigen::ComplexEigenSolver<Eigen::MatrixXcd> ref(A);

    const Result result = method.solve(A);

    ASSERT_EQ(result.solver_status, SolverStatus::Converged);
    ASSERT_EQ(result.eig_val.size(), 3);
    EXPECT_LT(maxMatchingError(result.eig_val, ref.eigenvalues()), 1e-8);
}

TEST(QRMethodTest, RealMatrixWithComplexPairDoesNotConverge) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(200, 1e-10);

    Eigen::MatrixXd A(2, 2);
    A << 0, -1,
         1,  0;

    const Result result = method.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
    EXPECT_EQ(result.iteration_count, 200);
}

TEST(QRMethodTest, OneResidualPerIteration) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(1000, 1e-10);

    Eigen::MatrixXd A(3, 3);
    A << 4, 1, 0,
         1, 3, 1,
         0, 1, 1;

    const Result result = method.solve(A);

    ASSERT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_EQ(result.residual_history.size(),
              static_cast<size_t>(result.iteration_count));
}

TEST(QRMethodTest, ResultMetadataIsFilled) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    const Result result = method.solve(A);

    EXPECT_EQ(result.solver_method, SolverMethod::QR);
    EXPECT_DOUBLE_EQ(result.tolerance, 1e-10);
}

TEST(QRMethodTest, NonSquareMatrixThrows) {
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method;
    Eigen::MatrixXd A(2, 3);
    A.setOnes();

    EXPECT_THROW(method.solve(A), std::invalid_argument);
}