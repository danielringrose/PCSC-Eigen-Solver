#ifndef EIGENVALUESOLVER_POWERMETHOD_H
#define EIGENVALUESOLVER_POWERMETHOD_H

#include <Eigen/Dense>

// using Scalar = std::variant<std::complex<double>, double>;
// using Vector = std::variant<Eigen::VectorXcd, Eigen::VectorXd>;
// using Matrix = std::variant<Eigen::MatrixXcd, Eigen::MatrixXd>;

template <typename MatrixType> class PowerMethod {
public:
    void solve(
        const Eigen::Matrix<MatrixType, Eigen::Dynamic, Eigen::Dynamic>& A,
        const int max_iter,
        std::complex<double> &eigval,
        Eigen::VectorXcd &eigvec
        );
};


#endif //EIGENVALUESOLVER_POWERMETHOD_H
