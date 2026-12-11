#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <utility>

#include "QRDecomposition.hpp"

using cd = std::complex<double>;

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

TEST(QRDecompositionTest, RIsUpperTriangularWithNonNegativeDiagonal) {
    Eigen::MatrixXd A(4, 4);
    A << 4, 1, 0, 2,
         1, 3, 1, 0,
         0, 1, 2, 1,
         2, 0, 1, 1;

    QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd> decomposition;
    auto [Q, R] = decomposition.decompose(A);

    const Eigen::MatrixXd I = Eigen::MatrixXd::Identity(4, 4);

    EXPECT_NEAR((A - Q * R).norm(), 0.0, 1e-10);
    EXPECT_NEAR((Q.adjoint() * Q - I).norm(), 0.0, 1e-10);
    EXPECT_EQ(R.triangularView<Eigen::StrictlyLower>().toDenseMatrix().norm(), 0.0);
    for (int i = 0; i < 4; ++i) {
        EXPECT_GE(R(i, i), 0.0);
    }
}

TEST(QRDecompositionTest, ReconstructsComplexMatrix) {
    Eigen::MatrixXcd A(3, 3);
    A << cd(1, 1),  cd(2, 0),  cd(0, -1),
         cd(0, 2),  cd(1, -1), cd(3, 0),
         cd(-1, 0), cd(0, 1),  cd(2, 2);

    QRDecomposition<Eigen::MatrixXcd, Eigen::VectorXcd> decomposition;
    auto [Q, R] = decomposition.decompose(A);

    const Eigen::MatrixXcd I = Eigen::MatrixXcd::Identity(3, 3);

    EXPECT_NEAR((A - Q * R).norm(), 0.0, 1e-10);
    EXPECT_NEAR((Q.adjoint() * Q - I).norm(), 0.0, 1e-10);
    EXPECT_EQ(R.triangularView<Eigen::StrictlyLower>().toDenseMatrix().norm(), 0.0);
}