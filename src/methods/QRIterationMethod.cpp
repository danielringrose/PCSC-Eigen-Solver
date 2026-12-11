/**
 * @file QRIterationMethod.cpp
 * @brief Implementation of QRIteration class
 */
#include <Eigen/Dense>
#include "Result.hpp"
#include "QRIterationMethod.hpp"
#include "QRDecomposition.hpp"
#include <algorithm>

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

    this->squareCheck(A);

    QRDecomposition<MatrixType, VectorType> decomposition;
    for(k = 0; k < this->max_iter && !converged; k++){
        const auto mu = this->shift(A_k);
        A_k = A_k - I*mu;
        auto qr = decomposition.decompose(A_k);
        Q_k = std::move(qr.first);
        R_k = std::move(qr.second);
        A_k = R_k*Q_k + I*mu;
        converged = true;
        std::vector<double> res_vec_i;

        for(int i = 1; i < matrix_size; i++){
            double scale = std::abs(A_k(i-1,i-1)) + std::abs(A_k(i,i));
            double residual = std::abs(A_k(i,i-1));
            res_vec_i.push_back(residual);
            if(residual > this->tolerance * scale){
                converged = false;
                }
            }
            res_vec.push_back(*std::max_element(res_vec_i.begin(), res_vec_i.end()));
        }
    for(int i = 0; i < matrix_size; i++){
        x_k(i) = A_k(i,i);
    }
    
    
    
    SolverStatus solver_status;
    if (converged) {solver_status = SolverStatus::Converged;}
    else {solver_status = SolverStatus::MaxIterations;}

    Eigen::VectorXcd eig_val = x_k.template cast<std::complex<double>>();
    Eigen::MatrixXcd eig_vec{};

    Result result = this->returnResult(
        x_k, Eigen::VectorXcd(), this->getMethod(), solver_status, k, res_vec
        );
    return result;
}

template class QRIterationMethod<Eigen::MatrixXd, Eigen::VectorXd>;
template class QRIterationMethod<Eigen::MatrixXcd, Eigen::VectorXcd>;
