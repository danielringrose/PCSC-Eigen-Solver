#ifndef EIGENVALUESOLVER_MAKESOLVER_HPP
#define EIGENVALUESOLVER_MAKESOLVER_HPP

#include "Input.hpp"
#include "EigenSolver.hpp"
#include "InvPowerShiftMethod.hpp"
#include "PowerMethod.hpp"
#include "QRMethod.hpp"
#include <Eigen/Dense>
#include <stdexcept>
#include <memory>

template <typename MatrixType, typename ShiftType>
std::unique_ptr<EigenSolver<MatrixType>> makeSolver(
    const InputData<Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>, ShiftType> & input) {
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    using Vector = Eigen::Matrix<MatrixType, Eigen::Dynamic, 1>;
    switch (input.target_eigval) {
        case Target::Largest:
            if (input.solver_method == SolverMethod::InverseShift) {
                throw std::invalid_argument("Largest absolute eigenvalue cannot be calculated using the inverse power method.");
            }
            if (input.solver_method == SolverMethod::Power) {
                return std::make_unique<PowerMethod<MatrixType>>(input.max_iterations, input.tolerance);
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::Smallest:
            if (input.solver_method == SolverMethod::Power) {
                throw std::invalid_argument("Smallest absolute eigenvalue cannot be calculated using the power method.");
            }
            if (input.solver_method == SolverMethod::InverseShift) {
                return std::make_unique<InvPowerShiftMethod<MatrixType, ShiftType>>(0, input.max_iterations, input.tolerance);
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::All:
            if (input.solver_method != SolverMethod::QR) {
                throw std::invalid_argument("QR method must be used to solve for all eigenvalues.");
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::Closest:
            if (input.solver_method != SolverMethod::InverseShift) {
                throw std::invalid_argument("Inverse power method with shift must be used to solve the closest eigenvalue to a specified shift.");
            }
            return std::make_unique<InvPowerShiftMethod<MatrixType, ShiftType>>(
                    input.shift, input.max_iterations, input.tolerance);
    }
}

#endif //EIGENVALUESOLVER_MAKESOLVER_HPP
