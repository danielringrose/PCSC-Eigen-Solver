/**
 * @file QRIterationMethod.cpp
 * @brief Implementation of QRIteration class
 */
#include <Eigen/Dense>
#include "Result.hpp"
#include "QRIterationMethod.hpp"
#include "QRDecomposition.hpp"

template <typename MatrixType,typename VectorType>
QRIterationMethod<MatrixType,VectorType>::QRIterationMethod(int iter, double tol) : EigenSolver<typename MatrixType::Scalar>(iter, tol){}

/**
 * @brief QR method with subdiagonal convergence check
 * 
 * Converge checks each subdiagonal value against the sum of the adjacent
 * diagonal values scaled by the tolerance.
 */

template <typename MatrixType, typename VectorType>
Result QRIterationMethod<MatrixType, VectorType>::solve(const MatrixType& A){
    int matrix_size = A.cols();
    MatrixType Q_k(matrix_size,matrix_size);
    MatrixType R_k(matrix_size, matrix_size);
    VectorType x_k(matrix_size); 
    MatrixType A_k = A;
    MatrixType I =  MatrixType::Identity(matrix_size,matrix_size);
    std::vector<double> res_vec;

    bool converged = false;
    int k;

    QRDecomposition<MatrixType, VectorType> decomposition;
    for(k = 0; k < this->max_iter && !converged; k++){
        const auto mu = this->shift(A_k);
        A_k = A_k - I*mu;
        auto qr = decomposition.decompose(A_k);
        Q_k = std::move(qr.first);
        R_k = std::move(qr.second);
        A_k = R_k*Q_k + I*mu;
        converged = true;
        for(int i = 1; i < matrix_size; i++){
            double scale = std::abs(A_k(i-1,i-1)) + std::abs(A_k(i,i));
            res_vec.push_back(scale);
            if(std::abs(A_k(i,i-1)) > this->tolerance * scale){
                converged = false;
                }
            }
        }
    for(int i = 0; i < matrix_size; i++){
        x_k(i) = A_k(i,i);
    }
    
    Result QR_Result;
    //use result thing in eigensolve
    if(converged){QR_Result.solver_status = SolverStatus::Converged;}
    else{QR_Result.solver_status = SolverStatus::MaxIterations;}
    QR_Result.residual_history = res_vec;
    QR_Result.iteration_count = k;
    QR_Result.eig_val = x_k;
    QR_Result.solver_method = SolverMethod::QR;
    QR_Result.iteration_count = k;

    return QR_Result;
}

template class QRIterationMethod<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRIterationMethod<Eigen::MatrixXcd, Eigen::VectorXcd>;
