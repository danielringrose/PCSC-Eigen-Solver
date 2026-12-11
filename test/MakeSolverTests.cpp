#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <memory>
#include <stdexcept>
#include <variant>

#include "Input.hpp"
#include "MakeSolver.hpp"

using cd = std::complex<double>;
using RealInput = InputData<Eigen::MatrixXd, double>;
using ComplexInput = InputData<Eigen::MatrixXcd, cd>;

namespace {
/// Real input on diag(1, 5, 9).
RealInput realInput(Target target, SolverMethod method, double shift = 0.0) {
    RealInput input{};
    input.A = Eigen::Vector3d(1.0, 5.0, 9.0).asDiagonal();
    input.target_eigval = target;
    input.solver_method = method;
    input.shift = shift;
    input.max_iterations = 1000;
    input.tolerance = 1e-10;
    return input;
}

template <typename Derived, typename Base>
bool isA(const std::unique_ptr<Base>& p) {
    return dynamic_cast<Derived*>(p.get()) != nullptr;
}
}

TEST(MakeSolverTest, ValidCombinationsBuildTheRightSolver) {
    using Power = PowerMethod<double>;
    using Inverse = InvPowerShiftMethod<double, double>;
    using QR = QRMethod<Eigen::MatrixXd, Eigen::VectorXd>;

    EXPECT_TRUE(isA<Power>(makeSolver(realInput(Target::Largest, SolverMethod::Power))));
    EXPECT_TRUE(isA<QR>(makeSolver(realInput(Target::Largest, SolverMethod::QR))));
    EXPECT_TRUE(isA<Inverse>(makeSolver(realInput(Target::Smallest, SolverMethod::InverseShift))));
    EXPECT_TRUE(isA<QR>(makeSolver(realInput(Target::Smallest, SolverMethod::QR))));
    EXPECT_TRUE(isA<QR>(makeSolver(realInput(Target::All, SolverMethod::QR))));
    EXPECT_TRUE(isA<Inverse>(makeSolver(realInput(Target::Closest, SolverMethod::InverseShift, 4.0))));
}

TEST(MakeSolverTest, ComplexInputBuildsComplexSolver) {
    ComplexInput input{};
    input.A = Eigen::Vector2cd(cd(1, 1), cd(4, 0)).asDiagonal();
    input.target_eigval = Target::Closest;
    input.solver_method = SolverMethod::InverseShift;
    input.shift = cd(3, 0);

    EXPECT_TRUE((isA<InvPowerShiftMethod<cd, cd>>(makeSolver(input))));
}

TEST(MakeSolverTest, InvalidCombinationsThrow) {
    EXPECT_THROW(makeSolver(realInput(Target::Largest, SolverMethod::InverseShift)), std::invalid_argument);
    EXPECT_THROW(makeSolver(realInput(Target::Smallest, SolverMethod::Power)), std::invalid_argument);
    EXPECT_THROW(makeSolver(realInput(Target::All, SolverMethod::Power)), std::invalid_argument);
    EXPECT_THROW(makeSolver(realInput(Target::All, SolverMethod::InverseShift)), std::invalid_argument);
    EXPECT_THROW(makeSolver(realInput(Target::Closest, SolverMethod::Power, 4.0)), std::invalid_argument);
    EXPECT_THROW(makeSolver(realInput(Target::Closest, SolverMethod::QR, 4.0)), std::invalid_argument);
}

TEST(MakeSolverTest, ClosestUsesTheInputShift) {
    auto input = realInput(Target::Closest, SolverMethod::InverseShift, 4.8);
    Result result = makeSolver(input)->solve(input.A);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(5.0, 0.0)), 0.0, 1e-6);
}

TEST(MakeSolverTest, SmallestIgnoresTheInputShift) {
    // Shift 10 is closest to 9, but "smallest" must still give 1.
    auto input = realInput(Target::Smallest, SolverMethod::InverseShift, 10.0);
    Result result = makeSolver(input)->solve(input.A);
    EXPECT_NEAR(std::abs(result.eig_val(0) - cd(1.0, 0.0)), 0.0, 1e-6);
}

TEST(MakeSolverTest, IterationsAndToleranceArePassedThrough) {
    auto input = realInput(Target::All, SolverMethod::QR);
    input.A << 2, 1, 0,
               1, 3, 1,
               0, 1, 4;
    input.max_iterations = 2;
    input.tolerance = 1e-14;

    Result result = makeSolver(input)->solve(input.A);
    EXPECT_EQ(result.solver_status, SolverStatus::MaxIterations);
    EXPECT_EQ(result.iteration_count, 2);
    EXPECT_DOUBLE_EQ(result.tolerance, 1e-14);
}

TEST(MakeSolverTest, NonPositiveIterationsOrToleranceThrow) {
    auto input = realInput(Target::All, SolverMethod::QR);
    input.max_iterations = 0;
    EXPECT_THROW(makeSolver(input), std::invalid_argument);

    input = realInput(Target::Largest, SolverMethod::Power);
    input.tolerance = -1e-8;
    EXPECT_THROW(makeSolver(input), std::invalid_argument);
}