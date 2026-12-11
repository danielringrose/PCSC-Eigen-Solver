/**
 * @file Input.cpp
 * @brief Implementation of Input class
 */

#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>
#include <sstream>
#include <variant>
#include "Input.hpp"
#include "Reader.hpp"

namespace {
/** 
 * @brief Key pair for parsing input to the solver method.
 *
 * @param s command line argument to be parsed.
 * @return Desired solver method.
 */
SolverMethod toSolver(const std::string& s) {
    if (s == "power")   return SolverMethod::Power;
    if (s == "inverse") return SolverMethod::InverseShift;
    if (s == "qr")      return SolverMethod::QR;
    throw std::invalid_argument("Unknown solver: " + s);
    }
/** 
 * @brief Key pair for parsing input to the target eigen value.
 *
 * @param s command line argument to be parsed.
 * @return Target eigen value.
 */

Target toTarget(const std::string& s) {
    if (s == "largest")  return Target::Largest;
    if (s == "smallest") return Target::Smallest;
    if (s == "all")      return Target::All;
    if (s == "closest")  return Target::Closest;
    throw std::invalid_argument("Unknown target: " + s);
    }
}

/**
 * @return Returns the input data either with both a complex matrix and complex shift, or a real matrix and real shift.
 */
InputDataVariant Input::inputer(int argc, char*argv[]){ 
    std::string format;
    std::ifstream SourceFile;
    std::istringstream SourceCL;
    MatrixData matrix_data;
    std::ifstream file;
    SolverMethod solver = SolverMethod::QR;
    Target target = Target::All;
    int max_iterations = 10000;
    double tolerance = 1e-8;
    std::complex<double> shift = 0;

    char DecimalDelim = '.';
    char CorrectMatrix = 'n';

    if (argc>1){

        for (int i = 1; i<argc;i++){
            std::string arg = argv[i];
            bool takes_value = (arg == "--solver" || arg == "--target" || arg == "--maxit"
                                || arg == "--tol" || arg == "--shift");
            if (takes_value && i + 1 >= argc)
                throw std::invalid_argument("Missing value for " + arg);
            if(arg == "--solver") solver  = toSolver(argv[++i]);
            else if(arg == "--target") target = toTarget(argv[++i]);
            else if(arg == "--maxit") max_iterations = std::stoi(argv[++i]);
            else if(arg == "--tol") tolerance = std::stod(argv[++i]);
            else if(arg == "--shift") {
                std::istringstream ss(argv[++i]);
                if (!(ss >> shift) || !(ss >> std::ws).eof())
                 throw std::invalid_argument("Bad shift: use a real number like 1.0 or format complex numbers as (re,im) for \"re+(im)i\".");
            }
            else if (arg.rfind("--", 0) == 0) throw std::invalid_argument("Unknown option: " + arg);

            else if (SourceFile){
                std::string filename = arg;
                std::ifstream candidate(filename);
                    if (candidate) {
                        std::cout<<"File recognised"<<"\n";
                        SourceFile = std::move(candidate);
                        Reader reader;
                        matrix_data = reader.read(SourceFile, DecimalDelim, '\0');
                        std::cout<<matrix_data.matrix;
                        std::cout << std::endl;
                    }
                    else{
                        throw std::invalid_argument(std::string("File ") + arg + " not recognised");} 
                }
            }
            if (target == Target::Closest && shift == 0.0)
            std::cerr << "Warning: shift is 0, so the closest eigenvalue to 0 "
                         "(smallest in absolute value) is computed.\n";
        }

    else if (argc == 1){
        while(CorrectMatrix == 'n'){
            bool FileNotFound = 1;

            while(FileNotFound){
                std::cout<<"Input format(file path(\"file\"), CommandLine(\"cl\")): " << "\n";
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
                else if (format == "cl"){
                    std::string CLinput;
                    std::cout<<"Input Matrix, (ex: \"[1,2][3+5i,0]\" or \"1 2, 4 3+4i\"): ";
                    std::getline(std::cin >> std::ws, CLinput);
                    SourceCL.str(CLinput);
                    FileNotFound = 0;
                }
            }
            std::cout<<"Choose decimal deliminator \".\",\",\": ";
            std::cin>>DecimalDelim;

            if(format == "cl"){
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
            std::cout<<"Is this correct? (y,n): ";
            std::cin>>CorrectMatrix;
                if (CorrectMatrix == 'y'){break;}
            }
            std::string solver_string;
            std::string target_string;

            std::cout<<"Desired eigenvalue (\"all\", \"largest\", \"smallest\", closest(\"1\")): "<<"\n";
            std::cin>>target_string;
            if(target_string == "all"){target = Target::All;}
            else if(target_string == "largest"){target = Target::Largest;}
            else if(target_string == "smallest"){target = Target::Smallest;}
            else if(target_string == "closest"){target = Target::Closest;}
            
            std::cout<<"Choose desired solver (\"QR\", \"Power\", \"InverseShift\")";
            std::cin>>solver_string;
            if(solver_string == "QR"){solver = SolverMethod::QR;}
            else if(solver_string == "Power"){solver = SolverMethod::Power;}
            else if(solver_string == "InverseShift"){
                solver = SolverMethod::InverseShift;
                //shift
            }

            std::cout<<"Choose tolerance (\"0.00001\", \"1e-8\")";
            std::cin>>tolerance;

} else {throw std::invalid_argument("Please at least input a matrix or path to matrix file.");}

            const auto input_data_create = [&](auto matrix, auto shift) {
                using Matrix = decltype(matrix);
                using ShiftType = decltype(shift);
                InputData<Matrix,ShiftType> input_data{};
                input_data.A = std::move(matrix);
                if(argc ==1){
                }
                input_data.max_iterations = max_iterations;
                input_data.tolerance = tolerance;
                input_data.target_eigval = target;
                input_data.solver_method = solver;
                input_data.shift = shift;
                return input_data;
            };
            if (matrix_data.is_complex || shift.imag()) {
                return input_data_create(std::move(matrix_data.matrix), shift);
                }
            return input_data_create(Eigen::MatrixXd(matrix_data.matrix.real()), shift.real());
}