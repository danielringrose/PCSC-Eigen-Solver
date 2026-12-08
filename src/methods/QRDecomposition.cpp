#include <iostream>
#include <complex>
#include <variant>
#include <Eigen/Dense>
#include <utility>
#include "QRDecomposition.hpp"

template <typename Matrix, typename Vector>
std::pair<Matrix, Matrix> 
QRDecomposition<Matrix, Vector>::decompose(
    const Matrix& A){
    int matrix_size = A.cols();
    Matrix Q = Matrix::Zero(matrix_size, matrix_size);
    Matrix R = Matrix::Zero(matrix_size, matrix_size);
    
    Vector a_k(matrix_size, 1);
    Vector e_k = Vector::Zero(matrix_size);

    Vector u_n_core(matrix_size, 1); 
    Vector sum_core(matrix_size, 1);
    Vector u_k(matrix_size, 1);

    for(int k = 0; k < matrix_size; k++){
        a_k = A.col(k);//kth column of A
        u_k = a_k;
        for(int i = 0; i<k; i++){
            R(i,k) = Q.col(i).dot(u_k);
            u_k -= R(i,k) * Q.col(i);
        }
        R(k,k) = u_k.norm();
        e_k = u_k.normalized();
        Q.col(k) = e_k;
    }
    return {std::move(Q), std::move(R)};
}

template class QRDecomposition<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRDecomposition<Eigen::MatrixXcd, Eigen::VectorXcd>;


