
#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>

#include "PowerMethod.hpp"

TEST(PowerMethodTest, PositiveDominantEigenvalue)
{
    PowerMethod<double> pm;

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    std::complex<double> eigval;
    Eigen::VectorXcd eigvec;

    pm.solve(A, 1000, eigval, eigvec);

    EXPECT_NEAR(std::abs(eigval - std::complex<double>(3.0, 0.0)),
                0.0, 1e-6);
}

TEST(PowerMethodTest, NegativeDominantEigenvalue)
{
    PowerMethod<double> pm;

    Eigen::Matrix2d A;
    A << 2,  0,
         0, -3;

    std::complex<double> eigval;
    Eigen::VectorXcd eigvec;

    pm.solve(A, 1000, eigval, eigvec);

    EXPECT_NEAR(std::abs(eigval - std::complex<double>(-3.0, 0.0)),
                0.0, 1e-6);
}
