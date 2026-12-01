#include "PowerMethod.hpp"
#include <cassert>
#include <complex>
#include <Eigen/Dense>

// using Scalar = T;
// using Vector = std::variant<Eigen::VectorXcd, Eigen::VectorXd>;
// using Matrix = std::variant<Eigen::MatrixXcd, Eigen::MatrixXd>;

template <typename MatrixType> void PowerMethod<MatrixType>::solve(
    const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>& A,
    const int max_iter,
    std::complex<double> &eigval,
    Eigen::VectorXcd &eigvec
    ) {
    assert(A.cols() == A.rows());

    Eigen::VectorXcd b_k = Eigen::VectorXcd::Random(A.cols()).normalized();

    int iter = 0;

    while (iter < max_iter) {
        iter += 1;

        Eigen::VectorXcd b_k1 = A * b_k;

        if (b_k1.norm() == 0) {
            throw(-1);
        }

        b_k = b_k1.normalized();
    }

        eigvec = b_k;
        eigval = eigvec.dot(A * eigvec) / eigvec.dot(eigvec);
    }


template class PowerMethod<std::complex<double>>;
template class PowerMethod<double>;