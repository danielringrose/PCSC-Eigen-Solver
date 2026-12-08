#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>
#include <sstream>
#include "Input.hpp"
#include "Reader.hpp"

InputDataVariant Input::inputer(const std::string& file){
    std::string format;
    std::ifstream SourceFile;
    std::istringstream SourceCL;
    if (!file.empty()){
        SourceFile.open(file);
        format = "file";
    }
    
    else{
        bool FileNotFound = 1;

        while(FileNotFound){
            std::cout<<"Input format(file path(\"file\"), CommandLine(\"CL\")): " << "\n";
            std::cin>> format;
            std::string filename;
            
            if (format == "file"){
                std::cout<<"Input file name (ex. \"MyMatrix.csv\", \"matrix.txt\"): ";
                std::cin >> filename;
                std::ifstream candidate(filename);
                if (!candidate.is_open()) {
                    std::cerr << "File name not recognised"<<"\n";}
                else{
                    std::cout<<"File recognised"<<"\n";
                    SourceFile = std::move(candidate);
                    FileNotFound = 0;}
            }
            else if (format == "CL"){
                std::string CLinput;
                std::cout<<"Input Matrix, (ex: \"[1,2][3+5i,0]\" or \"1 2, 4 3+4i\"): ";
                std::getline(std::cin >> std::ws, CLinput);
                SourceCL.str(CLinput);
                FileNotFound = 0;
            }
        }
    }

    char DecimalDelim;
    std::cout<<"Choose decimal deliminator \".\",\",\": ";
    std::cin>>DecimalDelim;
    
    MatrixData matrix_data;

    if(format == "CL"){
        char RowDelim;
        std::cout<<"Choose matrix row deliminator \"\"],\")\": ";
        std::cin>>RowDelim;

        Reader reader;
        matrix_data = reader.read(SourceCL, DecimalDelim, RowDelim);
        }
    
    else{
        Reader reader;
        matrix_data = reader.read(SourceFile, DecimalDelim, '\0');
        }

    std::cout<<"The read " << matrix_data.matrix.cols()<< "x"<< matrix_data.matrix.cols()<< " matrix is:"<< "\n"<< matrix_data.matrix<<"\n";

    char CorrectMatrix = 'n';
    while(CorrectMatrix == 'n'){
        std::cout<<"Is this correct? (y,n): ";
        std::cin>>CorrectMatrix;
        if (CorrectMatrix == 'n'){//run inputc++
            break;
        }
        else if (CorrectMatrix == 'y'){
            break;
        }
    }   

    std::string solver_string;
    std::string target_string;
    SolverMethod solver;
    Target target;
    std::cout<<"Desired eigenvalue (\"all\", \"largest\", \"smallest\", k_th(\"1\")): "<<"\n";
    std::cin>>target_string;
        if(target_string == "all"){target = Target::All;}
        else if(target_string == "largest"){target = Target::Largest;}
        else if(target_string == "smallest"){target = Target::Smallest;}
        else if(target_string == "k_th"){target = Target::kth;}

    std::cout<<"Choose desired solver (\"QR\", \"Power\", \"InverseShift\")";
    std::cin>>solver_string;
        if(solver_string == "QR"){solver = SolverMethod::QR;}
        else if(solver_string == "Power"){solver = SolverMethod::Power;}
        else if(solver_string == "InverseShift"){solver = SolverMethod::InverseShift;}
    
    if (matrix_data.is_complex) {
        InputData<Eigen::MatrixXcd> input_data{};
        input_data.A = std::move(matrix_data.matrix);
        input_data.max_iterations = 10000;
        input_data.tolerance = 0.00000001;
        input_data.target_eigval = target;
        input_data.solver_method = solver;
        return input_data;
    }

    InputData<Eigen::MatrixXd> input_data{};
    input_data.A = matrix_data.matrix.real();
    input_data.max_iterations = 10000;
    input_data.tolerance = 1e-8;
    input_data.target_eigval = target;
    input_data.solver_method = solver;
    return input_data;
    
}


