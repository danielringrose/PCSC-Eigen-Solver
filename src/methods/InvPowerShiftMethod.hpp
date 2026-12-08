#ifndef EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H
#define EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H

#include <Eigen/Dense>
#include "Result.hpp"
#include "VectorIterationMethod.hpp"
#include <type_traits>

template <typename MatrixType, typename ShiftType> class InvPowerShiftMethod : public VectorIterationMethod<MatrixType> {
public:
    using Scalar = std::common_type_t<MatrixType, ShiftType>;
    using Matrix = Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>;
    using MatrixScalar = Eigen::Matrix<Scalar, Eigen::Dynamic, Eigen::Dynamic>;
    InvPowerShiftMethod(ShiftType shift, int iter = 500, double tol = 1E-6);
    Result solve(const Matrix& A) override;
protected:
    std::complex<double> convertEigenvalue(std::complex<double> mu_k) override;
    Eigen::VectorXcd recurrenceOperation(const Matrix& A, const Eigen::VectorXcd& b) override;
    SolverMethod getMethod() override;
private:
    ShiftType matrix_shift;
    MatrixScalar shiftMatrix(const Matrix& A);
    Eigen::ColPivHouseholderQR<MatrixScalar> lin_solver;
    void generateSolver(const MatrixScalar& A_shifted);
};


#endif //EIGENVALUESOLVER_INVPOWERSHIFTMETHOD_H
