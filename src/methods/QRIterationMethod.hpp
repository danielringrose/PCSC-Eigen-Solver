/**
 * @file QRIterationMethod.hpp
 * @brief Declaration of the QRIterationMethod class 
 */

#ifndef EIGENVALUESOLVER_QRITERATIONMETHOD_H
#define EIGENVALUESOLVER_QRITERATIONMETHOD_H

#include "EigenSolver.hpp"
#include "Result.hpp"

/**
 * @brief Parent class for QR method variations, holding the main algorithm.
 */

template <typename MatrixType, typename VectorType> 
class QRIterationMethod : public EigenSolver<typename MatrixType::Scalar> {
public:
    using Scalar = typename MatrixType::Scalar;

    /**
     * @brief Declares and checks input parameters for QR methods.
     *
     * @param iter maximum iterations for algorithm.
     * @param tol tolerance for subdiagonal convergence check.
     */
    QRIterationMethod(int iter, double tol);
    /** 
     * @brief Main algorithm for the QR method.
     *
     * Converge checks each subdiagonal value against the sum of the adjacent diagonal values scaled by the tolerance.
     * @param A matrix to find the eigen values of.
     * @return Result information defined in EigenSolver.cpp.
    */
    Result solve(const MatrixType& A) override;
protected:
    /**
     * @brief method to return the shift defined in the child classes.
     *
     * @param A For future shifts that are based on the input matrix.
     * @return shifted value at each iteration.
     */
    virtual Scalar shift(const MatrixType& A) const = 0;
};

#endif //EIGENVALUESOLVER_QRITERATIONMETHOD_H
