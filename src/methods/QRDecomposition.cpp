/**
 * @file QRDecomposition.cpp
 * @brief Implementation of QRDecomposition object
 */

#include <iostream>
#include <complex>
#include <variant>
#include <Eigen/Dense>
#include <utility>
#include "QRDecomposition.hpp"

template <typename MatrixType, typename VectorType>
std::pair<MatrixType, MatrixType> 
QRDecomposition<MatrixType, VectorType>::decompose(const MatrixType& A){
    int matrix_size = A.cols();
    MatrixType Q = MatrixType::Zero(matrix_size, matrix_size);
    MatrixType R = MatrixType::Zero(matrix_size, matrix_size);
    
    VectorType a_k(matrix_size, 1);
    VectorType e_k = VectorType::Zero(matrix_size);

    VectorType u_n_core(matrix_size, 1); 
    VectorType sum_core(matrix_size, 1);
    VectorType u_k(matrix_size, 1);

    for(int k = 0; k < matrix_size; k++){
        a_k = A.col(k);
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


