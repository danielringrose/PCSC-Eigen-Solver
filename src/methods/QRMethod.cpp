#include <complex>
#include <Eigen/Dense>
#include <utility>
#include <cmath>
#include "Result.hpp"
#include "QRDecomposition.hpp"
#include "QRMethod.hpp"

template <typename MatrixType, typename VectorType>
Result QRMethod<MatrixType, VectorType>::solve(const MatrixType& A,
        const int max_iter){
    int matrix_size = A.cols();
    double TOLERANCE = 0.001;
    MatrixType Q_k(matrix_size,matrix_size);
    MatrixType R_k(matrix_size, matrix_size);
    VectorType x_k(matrix_size);
    VectorType r_k(matrix_size);

    MatrixType A_k = A;
    bool converged = false;
    int k;
    QRDecomposition<MatrixType, VectorType> decomposition;
    for(k = 0; k < max_iter && !converged; k++){
        
        auto qr = decomposition.decompose(A_k);
        Q_k = std::move(qr.first);
        R_k = std::move(qr.second);
        A_k = R_k*Q_k;
        converged = true;
        for(int i = 1; i < matrix_size; i++){
            double scale = std::abs(A_k(i-1,i-1)) + std::abs(A_k(i,i));
            if(std::abs(A_k(i,i-1)) > TOLERANCE * scale){
                converged = false;
                }
            }
        }
    for(int i = 0; i < matrix_size; i++){
        x_k(i) = A_k(i,i);
    }
    
    Result QR_Result;
    if(k == max_iter){QR_Result.solver_status = SolverStatus::Converged;}
    else{QR_Result.solver_status = SolverStatus::MaxIterations;}
    QR_Result.eig_val = x_k;
    QR_Result.solver_method = SolverMethod::QR;
    QR_Result.iteration_count = k;
    

    return QR_Result;
}

template class QRMethod<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRMethod<Eigen::MatrixXcd, Eigen::VectorXcd>;
