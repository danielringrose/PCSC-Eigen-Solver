#ifndef INPUT_H
#define INPUT_H


#include <variant>
#include <Eigen/Dense>
#include <string>
#include "Result.hpp"

enum  class Target{Largest, Smallest, All, kth};

template <typename Matrix, typename ShiftType>
struct InputData {
    int max_iterations;
    double tolerance;
    Target target_eigval;
    SolverMethod solver_method;
    Matrix A;
    ShiftType shift;
};

using InputDataVariant = std::variant<InputData<Eigen::MatrixXd, double>,InputData<Eigen::MatrixXcd, std::complex<double>>>;

class Input{
    public:
    InputDataVariant inputer(int argc, char*argv[]);
};

#endif // INPUT_H