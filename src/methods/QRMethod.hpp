/**
 * @file QRMethod
 * @brief Declaration of standard QRMethod
 */
#ifndef EIGENVALUESOLVER_QRMETHOD_H
#define EIGENVALUESOLVER_QRMETHOD_H

#include "Result.hpp"
#include "QRIterationMethod.hpp"

/**
 * @brief child of QRIterationMethod to solve standard QR method.
 */

template <typename MatrixType, typename VectorType>
class QRMethod : public QRIterationMethod<MatrixType, VectorType> {
public: 
    /** 
     * @brief Runs standard QRIterationmethod with no shift
     * @param iter maximum iterations for algorithm.
     * @param tol tolerance for subdiagonal convergence check.
     */
    QRMethod(int iter = 500, double tol = 1E-6);
    
protected:
    using Scalar = typename MatrixType::Scalar;

    /**
     * @brief Applies zero shift to QR iteration method.
     * @param A for future shift methods that are based on A_k.
     */
    Scalar shift(const MatrixType& A) const override;

    /**
     * @brief Gets the method from Eigensolver.cpp
     */
    SolverMethod getMethod() override;
};
#endif //EIGENVALUESOLVER_QRMETHOD_H