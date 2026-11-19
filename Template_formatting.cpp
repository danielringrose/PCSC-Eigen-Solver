#include <iostream>
#include <complex>
#include <variant>
#include <Eigen/Dense>


using cd = std::complex<double>;
using Matrix_types = std::variant<Eigen::MatrixXi,Eigen::MatrixXd,Eigen::MatrixXcd,Eigen::MatrixXf>;

template <class Matrix_type>
void power_method(const Matrix_type& A){
    Matrix_type B = A.adjoint() * A; //apparently costs the same as transpose
    std::cout << "A^T*A = " << B << "\n";
}

template <class Matrix_type>
void QR_method(const Matrix_type& A){
    Matrix_type C = A * A;
    std::cout << "A*A = " << C << "\n";
}

int main() {
    Eigen::MatrixXcd input_c(2, 2);
    input_c << cd(1, -1),2,3,4;

    Eigen::MatrixXf input_f(2, 2);
    input_f << 1,2,3,4;

    Matrix_types variant_matrix_c = input_c;
    Matrix_types variant_matrix_f = input_f;

    std::visit([](const auto& A) { power_method(A); }, variant_matrix_c);
    std::visit([](const auto& A) { QR_method(A); }, variant_matrix_c);
    std::visit([](const auto& A) { power_method(A); }, variant_matrix_f);
    std::visit([](const auto& A) { QR_method(A); }, variant_matrix_f);
}




//Eigen::MatrixXd A;
//Eigen::MatrixXf A;
//Eigen::MatrixXc A;

//int main{
//    std::variant<Eigen::MatrixXi,Eigen::MatrixXd,Eigen::MatrixXcd> A //if only input 1 matrix

//    std::cin >> A; //input function whatever
    

//    std::visit([](const auto& matrix) {
//    std::cout << matrix << '\n';
//}, A);