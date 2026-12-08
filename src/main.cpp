#include <iostream>
#include <fstream>
#include "Input.hpp"
#include "Reader.hpp"
#include "QRMethod.hpp"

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
        using Matrix = std::decay_t<decltype(input_data.A)>;
        using Vector = Eigen::Matrix<typename Matrix::Scalar, Eigen::Dynamic, 1>;
        
        if(input_data.solver_method == SolverMethod::QR){
            QRMethod<Matrix, Vector> qr_method;
            return qr_method.solve(input_data.A, input_data.max_iterations);
        }
        else if(input_data.solver_method == SolverMethod::Power){
            std::cerr << "Not implemented";
        }
        else if(input_data.solver_method == SolverMethod::InverseShift){
            std::cerr << "Not implemented";
        }

    }, input_data);
    
    
    
    std::cout<<result_data.eig_val;
    
    return 0;


    
}


