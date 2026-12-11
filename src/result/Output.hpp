/**
 * @file Output.hpp
 * @brief Printing and file output of solver results.
 */

#ifndef EIGENVALUESOLVER_OUTPUT_HPP
#define EIGENVALUESOLVER_OUTPUT_HPP

#include <iostream>
#include "Input.hpp"
#include "Result.hpp"
#include <stdexcept>
#include <fstream>

/// Functions that present results to the console or write them to files.
namespace output {
    /// Helpers for printResult.
    namespace util {
        /**
         * @brief Prints a complex number as "a + bj" or "a - bj".
         *
         * @param z The number to print.
         */
        inline void printComplex(const std::complex<double>& z) {
            std::cout << z.real();
            if (z.imag() < 0) {std::cout << " - " << std::abs(z.imag()) << "j";}
            else {std::cout << " + " << z.imag() << "j";}
        }

        /**
         * @brief Prints the entry of largest or smallest absolute value.
         *
         * @param v Eigenvalues to search.
         * @param target Target::Largest for the maximum, anything else for the minimum.
         */
        inline void printExtremeAbs(const Eigen::VectorXcd& v, const Target target) {
            int idx;
            if (target == Target::Largest) {v.cwiseAbs().maxCoeff(&idx);}
            else {v.cwiseAbs().minCoeff(&idx);}
            printComplex(v(idx));
        }
    }

    /**
     * @brief Prints the requested eigenvalue(s) to the console.
     *
     * Warns on std::cerr if the solver stopped at the iteration limit.
     *
     * @param input Parsed input, used for the target and shift.
     * @param result Solver output.
     */
    template <typename Matrix, typename ShiftType>
    void printResult(const InputData<Matrix, ShiftType>& input, const Result& result) {
        if (result.solver_status != SolverStatus::Converged) {
            std::cerr << "The solver did not converge to a solution after "
            << result.iteration_count << " iterations. The final step yielded the following.\n";
        }
        switch (input.target_eigval) {
            case Target::Largest:
                std::cout << "The largest eigenvalue by absolute value is:" << std::endl;
                util::printExtremeAbs(result.eig_val, input.target_eigval);
                break;
            case Target::Smallest:
                std::cout << "The smallest eigenvalue by absolute value is:" << std::endl;
                util::printExtremeAbs(result.eig_val, input.target_eigval);
                break;
            case Target::All:
                std::cout << "The eigenvalues of the matrix are:" << std::endl;
                for (int i = 0; i < result.eig_val.size(); i++) {
                    util::printComplex(result.eig_val(i));
                    std::cout << std::endl;
                }
                break;
            case Target::Closest:
                std::cout << "The closest eigenvalue to ";
                util::printComplex(input.shift);
                std::cout << " is:" << std::endl;
                util::printComplex(result.eig_val(0));
                break;
        } std::cout << std::endl;
    }

    /**
     * @brief Writes the eigenvalues to a CSV file, one "real,imag" line each.
     *
     * @param filepath Output file path.
     * @param result Solver output.
     * @throws std::runtime_error if the file cannot be opened.
     */
    inline void writeCSV(const std::string& filepath, const Result& result) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            throw std::runtime_error("Error opening output file " + filepath);
        }
        file.setf(std::ios::scientific);
        file.precision(15);
        for (int i = 0; i < result.eig_val.size(); i++) {
            file << result.eig_val(i).real() << "," << result.eig_val(i).imag() << std::endl;
        }
    }

    /**
     * @brief Writes the residual history to a file, one value per line.
     * 
     * @param filepath Output file path.
     * @param result Solver output.
     * @throws std::runtime_error if the file cannot be opened.
     */
    inline void writeResiduals(const std::string& filepath, const Result& result) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            throw std::runtime_error("Error opening output file " + filepath);
        }
        file.setf(std::ios::scientific);
        file.precision(15);
        for (std::size_t i = 0; i < result.residual_history.size(); i++) {
            file << result.residual_history[i] << std::endl;
        }
    }
}

#endif //EIGENVALUESOLVER_OUTPUT_HPP