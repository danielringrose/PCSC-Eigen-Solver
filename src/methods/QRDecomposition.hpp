#ifndef QRDECOMPOSITION_H
#define QRDECOMPOSITION_H

#include <Eigen/Dense>
#include <utility>

template <typename Matrix, typename Vector>
class QRDecomposition {
public: 
std::pair<Matrix, Matrix> decompose(
    const Matrix& A);
};

extern template class QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd>;
extern template class QRDecomposition<Eigen::MatrixXcd, Eigen::VectorXcd>;

#endif 
