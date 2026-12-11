/**
 * @file QRMethod.hpp
 * @brief Unshifted QR iteration: repeatedly factor @f$ A_k = Q_k R_k @f$ and set @f$ A_{k+1} = R_k Q_k @f$.
 */
#ifndef EIGENVALUESOLVER_QRMETHOD_H
#define EIGENVALUESOLVER_QRMETHOD_H

#include "Result.hpp"
#include "QRIterationMethod.hpp"

template <typename MatrixType, typename VectorType>
class QRMethod : public QRIterationMethod<MatrixType, VectorType> {
public: 
    /** 
     * @brief Constructs standard unshifted QRIterationmethod solver.
     *
     * @param iter maximum iterations for algorithm.
     * @param tol tolerance for subdiagonal convergence check.
     */
    QRMethod(int iter = 500, double tol = 1E-6);
    
protected:
    using Scalar = typename MatrixType::Scalar;

    /**
     * @brief Shift used at each QR step; always zero for the unshifted method.

     * @param A Current iterate A_k (unused).
     * @return Zero.
     */
    Scalar shift(const MatrixType& A) const override;

    /**
     * @brief Identifies the utilized eigenvalue solver.
     *
     * @returns SolverMethod::QR
     */
    SolverMethod getMethod() override;
};
#endif //EIGENVALUESOLVER_QRMETHOD_H