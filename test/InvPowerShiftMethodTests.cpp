#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <stdexcept>

#include "InvPowerShiftMethod.hpp"

using cd = std::complex<double>;

TEST(InvPowerShiftMethod, PositiveNonDominantEigenvalueNoShift)
{
    InvPowerShiftMethod<double, double> ipm(0.0, 1000, 1E-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = ipm.solve(A);

    EXPECT_NEAR(std::abs(result.eig_val(0) - std::complex<double>(2.0, 0.0)),
                0.0, 1e-6);
}

TEST(InvPowerShiftMethod, NonNegativeNonDominantEigenvalueNoShift)
{
    InvPowerShiftMethod<double, double> ipm(0.0, 1000, 1E-10);

    Eigen::Matrix2d A;
    A << 2,  0,
         0, -3;

    Result result = ipm.solve(A);

    EXPECT_NEAR(std::abs(result.eig_val(0) - std::complex<double>(2.0, 0.0)),
                0.0, 1e-6);
}