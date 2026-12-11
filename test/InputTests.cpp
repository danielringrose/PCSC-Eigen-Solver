#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "Input.hpp"

using cd = std::complex<double>;
using RealInput = InputData<Eigen::MatrixXd, double>;
using ComplexInput = InputData<Eigen::MatrixXcd, cd>;

class InputTest : public ::testing::Test {
protected:
    std::filesystem::path real_file;
    std::filesystem::path complex_file;

    void SetUp() override {
        const auto dir = std::filesystem::temp_directory_path();
        real_file = dir / "input_test_real.csv";
        complex_file = dir / "input_test_complex.csv";

        std::ofstream(real_file) << "4,2\n-1,1\n";
        std::ofstream(complex_file) << "1+2i,0\n0,3\n";
    }

    void TearDown() override {
        std::filesystem::remove(real_file);
        std::filesystem::remove(complex_file);
    }

    static InputDataVariant run(std::vector<std::string> args) {
        args.insert(args.begin(), "eigen_solver");
        std::vector<char*> argv;
        for (auto& arg : args) {
            argv.push_back(arg.data());
        }
        Input input;
        return input.inputer(static_cast<int>(argv.size()), argv.data());
    }
};

TEST_F(InputTest, ParsesAllOptions) {
    auto data = run({real_file.string(), "--solver", "inverse", "--target", "closest",
                     "--shift", "2.5", "--maxit", "200", "--tol", "1e-9"});

    ASSERT_TRUE(std::holds_alternative<RealInput>(data));
    const auto& input = std::get<RealInput>(data);

    EXPECT_EQ(input.solver_method, SolverMethod::InverseShift);
    EXPECT_EQ(input.target_eigval, Target::Closest);
    EXPECT_DOUBLE_EQ(input.shift, 2.5);
    EXPECT_EQ(input.max_iterations, 200);
    EXPECT_DOUBLE_EQ(input.tolerance, 1e-9);
}

TEST_F(InputTest, ReadsRealMatrixFromFile) {
    auto data = run({real_file.string(), "--solver", "qr", "--target", "all"});

    ASSERT_TRUE(std::holds_alternative<RealInput>(data));
    Eigen::MatrixXd expected(2, 2);
    expected << 4, 2,
               -1, 1;

    EXPECT_TRUE(std::get<RealInput>(data).A.isApprox(expected));
}

TEST_F(InputTest, ReadsComplexMatrixFromFile) {
    auto data = run({complex_file.string(), "--solver", "qr", "--target", "all"});

    ASSERT_TRUE(std::holds_alternative<ComplexInput>(data));
    Eigen::MatrixXcd expected(2, 2);
    expected << cd(1, 2), cd(0, 0),
                cd(0, 0), cd(3, 0);

    EXPECT_TRUE(std::get<ComplexInput>(data).A.isApprox(expected));
}

TEST_F(InputTest, PathOnlyUsesDefaults) {
    auto data = run({real_file.string()});

    ASSERT_TRUE(std::holds_alternative<RealInput>(data));
    const auto& input = std::get<RealInput>(data);

    EXPECT_EQ(input.solver_method, SolverMethod::QR);
    EXPECT_EQ(input.target_eigval, Target::All);
}

TEST_F(InputTest, PathAfterOptions) {
    auto data = run({"--solver", "qr", "--target", "all", real_file.string()});

    ASSERT_TRUE(std::holds_alternative<RealInput>(data));
    EXPECT_EQ(std::get<RealInput>(data).A.rows(), 2);
}

TEST_F(InputTest, RealMatrixWithComplexShiftUsesComplexBranch) {
    auto data = run({real_file.string(), "--solver", "inverse", "--target", "closest",
                     "--shift", "(1,2)"});

    ASSERT_TRUE(std::holds_alternative<ComplexInput>(data));
    const auto& input = std::get<ComplexInput>(data);

    EXPECT_EQ(input.shift, cd(1.0, 2.0));
    EXPECT_DOUBLE_EQ(input.A(0, 0).real(), 4.0);
}

TEST_F(InputTest, InvalidArgumentsThrow) {
    const std::string path = real_file.string();

    EXPECT_THROW(run({path, "--solver", "jacobi"}), std::invalid_argument);
    EXPECT_THROW(run({path, "--target", "middle"}), std::invalid_argument);
    EXPECT_THROW(run({path, "--verbose", "1"}), std::invalid_argument);
    EXPECT_THROW(run({path, "--shift", "abc"}), std::invalid_argument);
    EXPECT_THROW(run({path, "--maxit"}), std::invalid_argument);
    EXPECT_THROW(run({"does_not_exist.csv", "--solver", "qr"}), std::invalid_argument);
}

TEST_F(InputTest, ComplexShiftWithoutParenthesesThrows) {
    EXPECT_THROW(run({real_file.string(), "--solver", "inverse", "--target", "closest",
                      "--shift", "1+2i"}),
                 std::invalid_argument);
}

TEST_F(InputTest, ClosestWithoutShiftWarnsAndUsesZero) {
    testing::internal::CaptureStderr();
    auto data = run({real_file.string(), "--solver", "inverse", "--target", "closest"});
    const std::string warning = testing::internal::GetCapturedStderr();

    ASSERT_TRUE(std::holds_alternative<RealInput>(data));
    EXPECT_DOUBLE_EQ(std::get<RealInput>(data).shift, 0.0);
    EXPECT_NE(warning.find("Warning"), std::string::npos);
}