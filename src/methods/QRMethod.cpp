#include <complex>
#include <Eigen/Dense>
#include <utility>
#include <cmath>
#include "Result.hpp"
#include "QRDecomposition.hpp"
#include "QRMethod.hpp"

template <typename Matrix, typename Vector>
Result QRMethod<Matrix, Vector>::solve(const Matrix& A,
        const int max_iter){
    int matrix_size = A.cols();
    double TOLERANCE = 0.001;
    Matrix Q_k(matrix_size,matrix_size);
    Matrix R_k(matrix_size, matrix_size);
    Vector x_k(matrix_size);
    Vector r_k(matrix_size);

    Matrix A_k = A;
    QRDecomposition<Matrix, Vector> decomposition;
    for(int k = 0; k < max_iter; k++){
        auto qr = decomposition.decompose(A_k);
        Q_k = std::move(qr.first);
        R_k = std::move(qr.second);
        A_k = R_k*Q_k;

        for(int i = 0; i < matrix_size; i++){
            x_k(i) = A_k(i,i).normalized();
        //r_k = abs(A*x_prev-Rayleigh*x);
        //x_prev = x_k
        //if (r_k < TOLERANCE){break;}
    }
    Result QR_Result;
    QR_Result.eigval = x_k;
    QR_Result.solver_method = SolverMethod::QR;

    return QR_Result;
}

template class QRMethod<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRMethod<Eigen::MatrixXcd, Eigen::VectorXcd>;
