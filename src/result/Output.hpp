#ifndef EIGENVALUESOLVER_OUTPUT_HPP
#define EIGENVALUESOLVER_OUTPUT_HPP

#include <iostream>
#include "Input.hpp"
#include "Result.hpp"
#include <stdexcept>
#include <fstream>

namespace output {
    namespace util {
        inline void printComplex(const std::complex<double>& z) {
            std::cout << z.real();
            if (z.imag() < 0) {std::cout << " - " << std::abs(z.imag()) << "j";}
            else {std::cout << " + " << z.imag() << "j";}
        }
        inline void printExtremeAbs(const Eigen::VectorXcd& v, const Target target) {
            int idx;
            if (target == Target::Largest) {v.cwiseAbs().maxCoeff(&idx);}
            else {v.cwiseAbs().minCoeff(&idx);}
            printComplex(v(idx));
        }
    }

    template <typename Matrix, typename ShiftType>
    void printResult(const InputData<Matrix, ShiftType>& input, const Result& result) {
        if (result.solver_status != SolverStatus::Converged) {
            std::cerr << "The solver did not converge to a solution after "
            << result.iteration_count << " iterations. The final step yielded the following.\n";
        };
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
    };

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
    };

    inline void writeResiduals(const std::string& filepath, const Result& result) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            throw std::runtime_error("Error opening output file " + filepath);
        }
        file.setf(std::ios::scientific);
        file.precision(15);
        for (int i = 0; i < result.residual_history.size(); i++) {
            file << result.residual_history[i] << std::endl;
        }
    };
}


#endif //EIGENVALUESOLVER_OUTPUT_HPP
