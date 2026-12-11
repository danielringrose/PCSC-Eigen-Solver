#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <stdexcept>

#include "PowerMethod.hpp"

using cd = std::complex<double>;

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

TEST(PowerMethodTest, ComplexConjugatePairDoesNotConverge)
{
    const int max_iter = 200;
    PowerMethod<double> pm(max_iter, 1e-10);

    Eigen::Matrix2d A;
    A << 0, -1,
         1,  0;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
    EXPECT_EQ(result.iteration_count, max_iter);
    EXPECT_EQ(result.residual_history.size(), static_cast<size_t>(max_iter));
}

TEST(PowerMethodTest, DominantComplexPairIn3x3DoesNotConverge)
{
    PowerMethod<double> pm(200, 1e-10);

    Eigen::Matrix3d A;
    A << 2, -2, 0,
         2,  2, 0,
         0,  0, 1;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
}

TEST(PowerMethodTest, OppositeSignEqualModulusDoesNotConverge)
{
    PowerMethod<double> pm(200, 1e-10);

    Eigen::Matrix2d A;
    A << 3,  0,
         0, -3;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
}

TEST(PowerMethodTest, SmallSpectralGapHitsMaxIterations)
{
    PowerMethod<double> pm(50, 1e-10);

    Eigen::Matrix2d A;
    A << 1, 0,
         0, 0.999;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
    EXPECT_EQ(result.iteration_count, 50);
}

TEST(PowerMethodTest, ReturnedVectorIsAnEigenvector)
{
    PowerMethod<double> pm(1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = pm.solve(A);
    ASSERT_EQ(result.solver_status, SolverStatus::Converged);

    Eigen::VectorXcd v = result.eig_vec.col(0);
    cd lambda = result.eig_val(0);
    Eigen::MatrixXcd Ac = A.cast<cd>();

    EXPECT_NEAR(v.norm(), 1.0, 1e-12);
    EXPECT_LT((Ac * v - lambda * v).norm(), 1e-6);
}

TEST(PowerMethodTest, MatchesEigenOnSymmetric4x4)
{
    PowerMethod<double> pm(1000, 1e-10);

    Eigen::Matrix4d A;
    A << 4, 1, 0, 0,
         1, 3, 1, 0,
         0, 1, 2, 1,
         0, 0, 1, 1;

    Eigen::SelfAdjointEigenSolver<Eigen::Matrix4d> ref(A);
    Eigen::Index idx;
    ref.eigenvalues().cwiseAbs().maxCoeff(&idx);
    double expected = ref.eigenvalues()(idx);

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(expected, 0.0)), 0.0, 1e-8);
}

TEST(PowerMethodTest, ComplexMatrixWithComplexDominantEigenvalue)
{
    PowerMethod<cd> pm(1000, 1e-10);

    Eigen::MatrixXcd A(2, 2);
    A << cd(0, 2), cd(0, 0),
         cd(0, 0), cd(1, 0);

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(0.0, 2.0)), 0.0, 1e-6);
}

TEST(PowerMethodTest, OneByOneMatrixConvergesImmediately)
{
    PowerMethod<double> pm;

    Eigen::MatrixXd A(1, 1);
    A << 5;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_EQ(result.iteration_count, 0);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(5.0, 0.0)), 0.0, 1e-12);
}

TEST(PowerMethodTest, ZeroMatrixGivesZeroEigenvalue)
{
    PowerMethod<double> pm;

    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(3, 3);

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0)), 0.0, 1e-12);
}

TEST(PowerMethodTest, ResultMetadataIsFilled)
{
    PowerMethod<double> pm(1000, 1e-10);

    Eigen::Matrix2d A;
    A << 2,  0,
         0, -3;

    Result result = pm.solve(A);

    EXPECT_EQ(result.solver_method, SolverMethod::Power);
    EXPECT_DOUBLE_EQ(result.tolerance, 1e-10);
    EXPECT_EQ(result.residual_history.size(),
              static_cast<size_t>(result.iteration_count + 1));
}

TEST(PowerMethodTest, NonSquareMatrixThrows)
{
    PowerMethod<double> pm;
    Eigen::MatrixXd A(2, 3);
    A.setOnes();

    EXPECT_THROW(pm.solve(A), std::invalid_argument);
}

TEST(PowerMethodTest, EmptyMatrixThrows)
{
    PowerMethod<double> pm;
    Eigen::MatrixXd A(0, 0);

    EXPECT_THROW(pm.solve(A), std::invalid_argument);
}

TEST(PowerMethodTest, InvalidConstructorArgumentsThrow)
{
    EXPECT_THROW(PowerMethod<double>(0, 1e-6), std::invalid_argument);
    EXPECT_THROW(PowerMethod<double>(-5, 1e-6), std::invalid_argument);
    EXPECT_THROW(PowerMethod<double>(100, 0.0), std::invalid_argument);
    EXPECT_THROW(PowerMethod<double>(100, -1e-6), std::invalid_argument);
}