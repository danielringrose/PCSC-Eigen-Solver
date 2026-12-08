
#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>

#include "QRMethod.hpp"

TEST(QRMethodTest)
{
    QRMethod<Eigen::MatrixXd, Eigen::VectorXd> method(1000, 1e-6);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    const Result result = method.solve(A);

    EXPECT_NEAR(std::abs(eigval - std::complex<double>(3.0, 0.0)),
                0.0, 1e-6);
}
