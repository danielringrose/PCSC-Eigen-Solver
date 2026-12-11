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

TEST(InvPowerShiftMethod, ShiftSelectsClosestEigenvalue)
{
    InvPowerShiftMethod<double, double> ipm(2.9, 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(3.0, 0.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, CloserShiftConvergesFaster)
{
    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    InvPowerShiftMethod<double, double> far(0.0, 1000, 1e-10);
    InvPowerShiftMethod<double, double> close(2.99, 1000, 1e-10);

    Result far_result = far.solve(A);
    Result close_result = close.solve(A);

    ASSERT_EQ(far_result.solver_status, SolverStatus::Converged);
    ASSERT_EQ(close_result.solver_status, SolverStatus::Converged);
    EXPECT_LT(close_result.iteration_count, far_result.iteration_count);
}

TEST(InvPowerShiftMethod, EquidistantShiftDoesNotConverge)
{
    InvPowerShiftMethod<double, double> ipm(2.5, 200, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
    EXPECT_EQ(result.iteration_count, 200);
}

TEST(InvPowerShiftMethod, ShiftSeparatesOppositeSignEigenvalues)
{
    InvPowerShiftMethod<double, double> ipm(-2.5, 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 3,  0,
         0, -3;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(-3.0, 0.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, ZeroShiftOnOppositeSignEigenvaluesDoesNotConverge)
{
    InvPowerShiftMethod<double, double> ipm(0.0, 200, 1e-10);

    Eigen::Matrix2d A;
    A << 3,  0,
         0, -3;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
}

TEST(InvPowerShiftMethod, RealMatrixComplexShiftFindsComplexEigenvalue)
{
    InvPowerShiftMethod<double, cd> ipm(cd(1.0, 1.9), 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 1, -2,
         2,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(1.0, 2.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, ConjugateShiftFindsConjugateEigenvalue)
{
    InvPowerShiftMethod<double, cd> ipm(cd(1.0, -1.9), 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 1, -2,
         2,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(1.0, -2.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, RealShiftOnComplexPairDoesNotConverge)
{
    InvPowerShiftMethod<double, double> ipm(1.0, 200, 1e-10);

    Eigen::Matrix2d A;
    A << 1, -2,
         2,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
}

TEST(InvPowerShiftMethod, ComplexMatrixRealShift)
{
    InvPowerShiftMethod<cd, double> ipm(0.9, 1000, 1e-10);

    Eigen::MatrixXcd A(2, 2);
    A << cd(0, 2), cd(0, 0),
         cd(0, 0), cd(1, 0);

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(1.0, 0.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, ComplexMatrixComplexShift)
{
    InvPowerShiftMethod<cd, cd> ipm(cd(0.0, 1.8), 1000, 1e-10);

    Eigen::MatrixXcd A(2, 2);
    A << cd(0, 2), cd(0, 0),
         cd(0, 0), cd(1, 0);

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(0.0, 2.0)), 0.0, 1e-6);
}

TEST(InvPowerShiftMethod, FindsEveryEigenvalueOfSymmetric4x4)
{
    Eigen::Matrix4d A;
    A << 4, 1, 0, 0,
         1, 3, 1, 0,
         0, 1, 2, 1,
         0, 0, 1, 1;

    Eigen::SelfAdjointEigenSolver<Eigen::Matrix4d> ref(A);

    for (int i = 0; i < 4; ++i) {
        double expected = ref.eigenvalues()(i);
        InvPowerShiftMethod<double, double> ipm(expected + 0.05, 1000, 1e-10);

        Result result = ipm.solve(A);

        EXPECT_EQ(result.solver_status, SolverStatus::Converged) << "eigenvalue " << i;
        EXPECT_NEAR(std::abs(result.eig_val(0) - cd(expected, 0.0)), 0.0, 1e-8)
            << "eigenvalue " << i;
    }
}

TEST(InvPowerShiftMethod, ReturnedVectorIsAnEigenvector)
{
    InvPowerShiftMethod<double, double> ipm(2.9, 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = ipm.solve(A);
    ASSERT_EQ(result.solver_status, SolverStatus::Converged);

    Eigen::VectorXcd v = result.eig_vec.col(0);
    cd lambda = result.eig_val(0);
    Eigen::MatrixXcd Ac = A.cast<cd>();

    EXPECT_NEAR(v.norm(), 1.0, 1e-12);
    EXPECT_LT((Ac * v - lambda * v).norm(), 1e-6);
}

TEST(InvPowerShiftMethod, ShiftEqualToEigenvalueThrows)
{
    InvPowerShiftMethod<double, double> ipm(3.0, 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    EXPECT_THROW(ipm.solve(A), std::invalid_argument);
}

TEST(InvPowerShiftMethod, SingularMatrixWithZeroShiftThrows)
{
    InvPowerShiftMethod<double, double> ipm(0.0, 1000, 1e-10);
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(3, 3);

    EXPECT_THROW(ipm.solve(A), std::invalid_argument);
}

TEST(InvPowerShiftMethod, OneByOneMatrixConvergesImmediately)
{
    InvPowerShiftMethod<double, double> ipm(1.0);

    Eigen::MatrixXd A(1, 1);
    A << 5;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_status, SolverStatus::Converged);
    EXPECT_EQ(result.iteration_count, 0);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(5.0, 0.0)), 0.0, 1e-12);
}

TEST(InvPowerShiftMethod, ResultMetadataIsFilled)
{
    InvPowerShiftMethod<double, double> ipm(2.9, 1000, 1e-10);

    Eigen::Matrix2d A;
    A << 4,  2,
        -1,  1;

    Result result = ipm.solve(A);

    EXPECT_EQ(result.solver_method, SolverMethod::InverseShift);
    EXPECT_DOUBLE_EQ(result.tolerance, 1e-10);
    EXPECT_EQ(result.residual_history.size(),
              static_cast<size_t>(result.iteration_count + 1));
}

TEST(InvPowerShiftMethod, NonSquareMatrixThrows)
{
    InvPowerShiftMethod<double, double> ipm(1.0);
    Eigen::MatrixXd A(2, 3);
    A.setOnes();

    EXPECT_THROW(ipm.solve(A), std::invalid_argument);
}

TEST(InvPowerShiftMethod, EmptyMatrixThrows)
{
    InvPowerShiftMethod<double, double> ipm(1.0);
    Eigen::MatrixXd A(0, 0);

    EXPECT_THROW(ipm.solve(A), std::invalid_argument);
}

TEST(InvPowerShiftMethod, InvalidConstructorArgumentsThrow)
{
    EXPECT_THROW((InvPowerShiftMethod<double, double>(1.0, 0, 1e-6)), std::invalid_argument);
    EXPECT_THROW((InvPowerShiftMethod<double, double>(1.0, -5, 1e-6)), std::invalid_argument);
    EXPECT_THROW((InvPowerShiftMethod<double, double>(1.0, 100, 0.0)), std::invalid_argument);
    EXPECT_THROW((InvPowerShiftMethod<double, double>(1.0, 100, -1e-6)), std::invalid_argument);
}