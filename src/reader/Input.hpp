/**
 * @file Input.hpp
 * @brief Decleration of Input class.
 */

#ifndef INPUT_H
#define INPUT_H

#include "Result.hpp"

/**
 * @brief Target eigen value(s) to be solved for.
 */

enum  class Target{Largest, Smallest, All, Closest};

/**
 * @brief input data variables necessary for solvers
 */

template <typename Matrix, typename ShiftType>
struct InputData {
    int max_iterations = 500;
    double tolerance = 1E-6;
    Target target_eigval = Target::All;
    SolverMethod solver_method = SolverMethod::QR;
    Matrix A; 
    ShiftType shift; /// Shift value for Inverse Power Shift solver or future implementation of shifted QR. 
};

using InputDataVariant = std::variant<InputData<Eigen::MatrixXd, double>,InputData<Eigen::MatrixXcd, std::complex<double>>>;

/**
 * @brief Stores the input data.
 */
class Input{
    public:

    /**
     * @brief Parses direct command line input or prompt input. Calls reader to read the input matrix.
     *
     * @param argc used to choose between full command line input and prompt input.
     * @param argv parsed as inputs for full command line input.
     * @return the input data, either as real or complex for the matrix and shift.
     */
    InputDataVariant inputer(int argc, char*argv[]);
};

#endif // INPUT_H