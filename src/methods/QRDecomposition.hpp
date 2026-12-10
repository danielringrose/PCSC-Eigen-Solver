/**
 * @file QRDecomposition.hpp
 * @brief Declaration of QRDecomposition class
 */
#ifndef QRDECOMPOSITION_H
#define QRDECOMPOSITION_H

#include <Eigen/Dense>
#include <utility>

/**
 * @brief Creates a QR decomposition
 */

template <typename MatrixType, typename VectorType>
class QRDecomposition {
public: 
    /**
     * @brief Decomposes the matrix.
     * @param A matrix to be decomposed.
     * @return pair of an orthogonal matrix Q and upper triangular matrix R.
     */
    std::pair<MatrixType, MatrixType> decompose(
    const MatrixType& A);
};

extern template class QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd>;
extern template class QRDecomposition<Eigen::MatrixXcd, Eigen::VectorXcd>;

#endif 
