#include <gtest/gtest.h>
#include <array>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/wait.h>

using cd = std::complex<double>;

namespace {
struct RunResult {
    std::string output;
    int status;
    bool exitedCleanly() const { return WIFEXITED(status) && WEXITSTATUS(status) == 0; }
};

// Looks for the executable from the usual places: build/test (where ctest runs),
// the project root, or build/. Set EIGEN_SOLVER_PATH to override.
std::string solverPath() {
    if (const char* env = std::getenv("EIGEN_SOLVER_PATH")) {
        return env;
    }
    for (const char* candidate : {"../src/eigen_solver", "build/src/eigen_solver", "src/eigen_solver"}) {
        if (std::filesystem::exists(candidate)) {
            return std::filesystem::absolute(candidate).string();
        }
    }
    throw std::runtime_error("eigen_solver executable not found, build it first");
}

RunResult runSolver(const std::string& args) {
    const std::string cmd = "\"" + solverPath() + "\" " + args + " 2>&1";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        throw std::runtime_error("Could not start eigen_solver");
    }
    std::string output;
    std::array<char, 256> buffer{};
    while (fgets(buffer.data(), buffer.size(), pipe)) {
        output += buffer.data();
    }
    return {output, pclose(pipe)};
}

cd parseComplex(const std::string& line) {
    std::istringstream ss(line);
    double re = 0, im = 0;
    char sign = '+';
    ss >> re >> sign >> im;
    return {re, sign == '-' ? -im : im};
}

std::string lineAfter(const std::string& output, const std::string& header) {
    auto pos = output.find(header);
    if (pos == std::string::npos) {
        return "";
    }
    std::istringstream rest(output.substr(pos + header.size()));
    std::string line;
    std::getline(rest >> std::ws, line);
    return line;
}
}

class SystemTest : public ::testing::Test {
protected:
    std::filesystem::path dir;

    void SetUp() override {
        dir = std::filesystem::temp_directory_path() / "eigen_solver_system_test";
        std::filesystem::create_directories(dir);
    }

    void TearDown() override {
        std::filesystem::remove_all(dir);
    }

    std::string writeMatrix(const std::string& name, const std::string& content) {
        auto path = dir / name;
        std::ofstream(path) << content;
        return "\"" + path.string() + "\"";
    }
};

TEST_F(SystemTest, PathOnlyPrintsAllEigenvalues) {
    auto run = runSolver(writeMatrix("diag.csv", "3,0,0\n0,-2,0\n0,0,1\n"));

    ASSERT_TRUE(run.exitedCleanly()) << run.output;
    EXPECT_NE(run.output.find("The eigenvalues of the matrix are:\n"
                              "3 + 0j\n"
                              "-2 + 0j\n"
                              "1 + 0j\n"), std::string::npos) << run.output;
}

TEST_F(SystemTest, PowerMethodPrintsLargestEigenvalue) {
    auto file = writeMatrix("nonsym.csv", "4,1\n2,3\n");
    auto run = runSolver(file + " --solver power --target largest --tol 1e-10");

    ASSERT_TRUE(run.exitedCleanly()) << run.output;
    cd value = parseComplex(lineAfter(run.output, "The largest eigenvalue by absolute value is:"));
    EXPECT_NEAR(std::abs(value - cd(5.0, 0.0)), 0.0, 1e-6) << run.output;
}

TEST_F(SystemTest, InverseMethodPrintsClosestEigenvalueToShift) {
    auto file = writeMatrix("sym.csv", "2,-1,0\n-1,2,-1\n0,-1,2\n");
    auto run = runSolver(file + " --solver inverse --target closest --shift 1.9");

    ASSERT_TRUE(run.exitedCleanly()) << run.output;
    cd value = parseComplex(lineAfter(run.output, "The closest eigenvalue to 1.9 + 0j is:"));
    EXPECT_NEAR(std::abs(value - cd(2.0, 0.0)), 0.0, 1e-6) << run.output;
}

TEST_F(SystemTest, ComplexMatrixPrintsSmallestEigenvalue) {
    // Hermitian matrix with eigenvalues 1 and 4.
    auto file = writeMatrix("herm.csv", "2,1+1i\n1-1i,3\n");
    auto run = runSolver(file + " --solver inverse --target smallest");

    ASSERT_TRUE(run.exitedCleanly()) << run.output;
    cd value = parseComplex(lineAfter(run.output, "The smallest eigenvalue by absolute value is:"));
    EXPECT_NEAR(std::abs(value - cd(1.0, 0.0)), 0.0, 1e-6) << run.output;
}

TEST_F(SystemTest, InvalidCombinationFailsWithMessage) {
    auto file = writeMatrix("sym.csv", "2,-1\n-1,2\n");
    auto run = runSolver(file + " --solver power --target all");

    EXPECT_FALSE(run.exitedCleanly());
    EXPECT_NE(run.output.find("QR method must be used to solve for all eigenvalues."),
              std::string::npos) << run.output;
}