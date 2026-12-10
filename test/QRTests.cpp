
#include <gtest/gtest.h>
#include <algorithm>
#include <Eigen/Dense>
#include <complex>

#include "QRMethod.hpp"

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
