#ifndef INPUT_H
#define INPUT_H


#include <variant>
#include <Eigen/Dense>
#include <string>
#include "Result.hpp"

enum  class Target{Largest, Smallest, All, kth};

template <typename Matrix>
struct InputData {
    int max_iterations;
    double tolerance;
    Target target_eigval;
    SolverMethod solver_method;
    Matrix A;
};

using InputDataVariant = std::variant<InputData<Eigen::MatrixXd>,InputData<Eigen::MatrixXcd>>;

class Input{
    public:
    InputDataVariant inputer(const std::string& file);
};

#endif // INPUT_H