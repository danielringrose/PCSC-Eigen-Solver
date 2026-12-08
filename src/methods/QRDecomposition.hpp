#ifndef QRDECOMPOSITION_H
#define QRDECOMPOSITION_H

#include <Eigen/Dense>
#include <utility>

template <typename MatrixType, typename VectorType>
class QRDecomposition {
public: 
std::pair<MatrixType, MatrixType> decompose(
    const MatrixType& A);
};

extern template class QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd>;
extern template class QRDecomposition<Eigen::MatrixXcd, Eigen::VectorXcd>;

#endif 
