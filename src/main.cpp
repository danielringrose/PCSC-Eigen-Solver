#include <iostream>
#include <fstream>
#include "Input.hpp"
#include "Reader.hpp"
#include "QRMethod.hpp"
#include "PowerMethod.hpp"
#include "InvPowerShiftMethod.hpp"

int main(int argc, char* argv[])
{
    Input input;
    InputDataVariant input_data;
    if(argc==1){
        input_data = input.inputer("");
    }
    else if(argc==2) {
        input_data = input.inputer(argv[1]);
    }
    else {
        std::cerr << "Input not recognised, run ./eigensolver or ./eigensovler file.path";
        return 2;
    }
    
    Result result_data = std::visit([](const auto& input_data) -> Result {
        using MatrixType = std::decay_t<decltype(input_data.A)>;
        using VectorType = Eigen::Matrix<typename MatrixType::Scalar, Eigen::Dynamic, 1>;
        using Scalar = typename MatrixType::Scalar;
        if(input_data.solver_method == SolverMethod::QR){
            QRMethod<MatrixType, VectorType> method(input_data.max_iterations, input_data.tolerance);
            return method.solve(input_data.A);
        }
        else if(input_data.solver_method == SolverMethod::Power){
            PowerMethod<Scalar> method(input_data.max_iterations, input_data.tolerance);
            return method.solve(input_data.A);
        }
        else if(input_data.solver_method == SolverMethod::InverseShift){
            InvPowerShiftMethod<Scalar, Scalar> method(input_data.max_iterations, input_data.tolerance);
            return method.solve(input_data.A);
        }

    }, input_data);
    
    
    
    std::cout<<result_data.eig_val;
    
    return 0;


    
}


