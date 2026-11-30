#include <iostream>
#include <complex>
#include <variant>
#include <Eigen/Dense>
#include <utility>

using cd = std::complex<double>;
using Matrix = std::variant<Eigen::MatrixXd,Eigen::MatrixXcd,Eigen::MatrixXf>;

template <class Matrix>
std::pari<Matrix, Matrix> QR_decomposition(const Matrix& A, int matrix_size){
    using Vector = Eigen::Matrix<typename Matrix::Scalar, Eigen::Dynamic, 1>;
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
    return {Q,R};
    }