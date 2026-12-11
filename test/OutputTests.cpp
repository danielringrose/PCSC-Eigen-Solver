#include <gtest/gtest.h>
#include <Eigen/Dense>
#include <complex>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "Input.hpp"
#include "Output.hpp"

using cd = std::complex<double>;
using RealInput = InputData<Eigen::MatrixXd, double>;

namespace {
/// Redirects a stream into a string for the lifetime of the object.
class StreamCapture {
public:
    explicit StreamCapture(std::ostream& stream) : stream_(stream), old_(stream.rdbuf(buffer_.rdbuf())) {}
    ~StreamCapture() { stream_.rdbuf(old_); }
    std::string str() const { return buffer_.str(); }
private:
    std::ostream& stream_;
    std::ostringstream buffer_;
    std::streambuf* old_;
};

Result makeResult(std::vector<cd> values, SolverStatus status = SolverStatus::Converged,
                  int iterations = 10, std::vector<double> residuals = {}) {
    Result result{};
    result.eig_val.resize(static_cast<Eigen::Index>(values.size()));
    for (std::size_t i = 0; i < values.size(); i++) {
        result.eig_val(static_cast<Eigen::Index>(i)) = values[i];
    }
    result.solver_status = status;
    result.iteration_count = iterations;
    result.residual_history = std::move(residuals);
    return result;
}

RealInput realInput(Target target, double shift = 0.0) {
    RealInput input{};
    input.target_eigval = target;
    input.shift = shift;
    return input;
}

std::string printed(const RealInput& input, const Result& result) {
    StreamCapture out(std::cout);
    output::printResult(input, result);
    return out.str();
}

std::vector<std::string> readLines(const std::filesystem::path& path) {
    std::ifstream file(path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

const std::string kBadPath = "/this_directory_does_not_exist/out.csv";
}


TEST(PrintResultTest, AllPrintsEveryEigenvalue) {
    Result result = makeResult({cd(3, 0), cd(1, 2), cd(1, -2)});
    EXPECT_EQ(printed(realInput(Target::All), result),
              "The eigenvalues of the matrix are:\n"
              "3 + 0j\n"
              "1 + 2j\n"
              "1 - 2j\n"
              "\n");
}

TEST(PrintResultTest, LargestAndSmallestUseAbsoluteValue) {
    Result result = makeResult({cd(2, 0), cd(-7, 0), cd(0, -0.5)});
    EXPECT_EQ(printed(realInput(Target::Largest), result),
              "The largest eigenvalue by absolute value is:\n-7 + 0j\n");
    EXPECT_EQ(printed(realInput(Target::Smallest), result),
              "The smallest eigenvalue by absolute value is:\n0 - 0.5j\n");
}

TEST(PrintResultTest, ClosestPrintsTheShift) {
    Result result = makeResult({cd(2, 0)});
    EXPECT_EQ(printed(realInput(Target::Closest, 1.9), result),
              "The closest eigenvalue to 1.9 + 0j is:\n2 + 0j\n");
}

TEST(PrintResultTest, WarnsOnStderrOnlyWhenNotConverged) {
    StreamCapture err(std::cerr);
    printed(realInput(Target::All), makeResult({cd(1, 0)}, SolverStatus::Converged));
    EXPECT_TRUE(err.str().empty());

    printed(realInput(Target::All), makeResult({cd(1, 0)}, SolverStatus::MaxIterations, 123));
    EXPECT_NE(err.str().find("did not converge"), std::string::npos);
    EXPECT_NE(err.str().find("123"), std::string::npos);
}


class OutputFileTest : public ::testing::Test {
protected:
    std::filesystem::path path;
    void SetUp() override { path = std::filesystem::temp_directory_path() / "output_test_file.csv"; }
    void TearDown() override { std::filesystem::remove(path); }
};

TEST_F(OutputFileTest, WriteCSVWritesRealImagPerLine) {
    output::writeCSV(path.string(), makeResult({cd(1.0 / 3.0, 0), cd(1.25, -2.5)}));

    auto lines = readLines(path);
    ASSERT_EQ(lines.size(), 2u);
    EXPECT_EQ(lines[0], "3.333333333333333e-01,0.000000000000000e+00");
    EXPECT_EQ(lines[1], "1.250000000000000e+00,-2.500000000000000e+00");
}

TEST_F(OutputFileTest, WriteResidualsWritesOneValuePerLine) {
    std::vector<double> residuals = {1.0, 0.5, 2.5e-9};
    output::writeResiduals(path.string(), makeResult({cd(1, 0)}, SolverStatus::Converged, 3, residuals));

    auto lines = readLines(path);
    ASSERT_EQ(lines.size(), residuals.size());
    for (std::size_t i = 0; i < lines.size(); i++) {
        EXPECT_DOUBLE_EQ(std::stod(lines[i]), residuals[i]);
    }
}

TEST(OutputFileErrorTest, UnopenablePathThrows) {
    Result result = makeResult({cd(1, 0)}, SolverStatus::Converged, 1, {1.0});
    EXPECT_THROW(output::writeCSV(kBadPath, result), std::runtime_error);
    EXPECT_THROW(output::writeResiduals(kBadPath, result), std::runtime_error);
}