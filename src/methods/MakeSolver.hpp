/**
 * @file MakeSolver.hpp
 * @brief Factory that builds the eigenvalue solver matching the user's input.
 */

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

/**
 * @brief Creates the solver for the requested target eigenvalue and method.
 *
 * Valid combinations:
 * | Target   | Power | InverseShift      | QR  |
 * |----------|-------|-------------------|-----|
 * | Largest  | yes   | no                | yes |
 * | Smallest | no    | yes (shift = 0)   | yes |
 * | All      | no    | no                | yes |
 * | Closest  | no    | yes (input shift) | no  |
 *
 * @tparam MatrixType Scalar type of the matrix entries (double or std::complex<double>).
 * @tparam ShiftType Scalar type of the shift (double or std::complex<double>).
 * @param input Parsed command-line input: target, method, shift, iterations and tolerance.
 * @return Owning pointer to the constructed solver.
 * @throws std::invalid_argument if the method cannot compute the requested target.
 */
template <typename MatrixType, typename ShiftType>
std::unique_ptr<EigenSolver<MatrixType>> makeSolver(
    const InputData<Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>, ShiftType> & input) {
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    using Vector = Eigen::Matrix<MatrixType, Eigen::Dynamic, 1>;
    switch (input.target_eigval) {
        case Target::Largest:
            // Inverse iteration converges to the smallest |lambda|, never the largest.
            if (input.solver_method == SolverMethod::InverseShift) {
                throw std::invalid_argument("Largest absolute eigenvalue cannot be calculated using the inverse power method.");
            }
            if (input.solver_method == SolverMethod::Power) {
                return std::make_unique<PowerMethod<MatrixType>>(input.max_iterations, input.tolerance);
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::Smallest:
            // Power iteration converges to the largest |lambda|, never the smallest.
            if (input.solver_method == SolverMethod::Power) {
                throw std::invalid_argument("Smallest absolute eigenvalue cannot be calculated using the power method.");
            }
            // Smallest |lambda| is the eigenvalue closest to 0, so use inverse iteration with shift 0.
            if (input.solver_method == SolverMethod::InverseShift) {
                return std::make_unique<InvPowerShiftMethod<MatrixType, ShiftType>>(0, input.max_iterations, input.tolerance);
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::All:
            // Only QR computes the full spectrum.
            if (input.solver_method != SolverMethod::QR) {
                throw std::invalid_argument("QR method must be used to solve for all eigenvalues.");
            }
            return std::make_unique<QRMethod<Matrix, Vector>>(input.max_iterations, input.tolerance);

        case Target::Closest:
            // Only shifted inverse iteration targets a user-given point.
            if (input.solver_method != SolverMethod::InverseShift) {
                throw std::invalid_argument("Inverse power method with shift must be used to solve the closest eigenvalue to a specified shift.");
            }
            return std::make_unique<InvPowerShiftMethod<MatrixType, ShiftType>>(
                    input.shift, input.max_iterations, input.tolerance);
    }
    throw std::invalid_argument("Unknown target eigenvalue.");
}

#endif //EIGENVALUESOLVER_MAKESOLVER_HPP