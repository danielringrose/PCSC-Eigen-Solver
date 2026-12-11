#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>

#include "PowerMethod.hpp"

TEST(PowerMethodTest, PositiveDominantEigenvalue)
{
    PowerMethod<double> pm(1000, 1E-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = pm.solve(A);

    EXPECT_NEAR(std::abs(result.eig_val(0) - std::complex<double>(3.0, 0.0)),
                0.0, 1e-6);
}

TEST(PowerMethodTest, NegativeDominantEigenvalue)
{
    PowerMethod<double> pm(1000, 1E-10);

    Eigen::Matrix2d A;
    A << 2,  0,
         0, -3;

    Result result = pm.solve(A);

    EXPECT_NEAR(std::abs(result.eig_val(0) - std::complex<double>(-3.0, 0.0)),
                0.0, 1e-6);
}
