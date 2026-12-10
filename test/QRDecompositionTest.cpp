#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <utility>

#include "QRDecomposition.hpp"

TEST(QRDecompositionTest, ReconstructsRealMatrix) {
    Eigen::MatrixXd A(2, 2);
    A << 4, 2,
        -1, 1;

    QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd> decomposition;
    auto [Q, R] = decomposition.decompose(A);

    const Eigen::MatrixXd I = Eigen::MatrixXd::Identity(2, 2);
    constexpr double tolerance = 1e-10;

    EXPECT_NEAR((A - Q * R).norm(), 0.0, tolerance);
    EXPECT_NEAR((Q.adjoint() * Q - I).norm(), 0.0, tolerance);
}