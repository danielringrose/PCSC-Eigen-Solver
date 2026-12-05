#include <iostream>
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>
#include <sstream>
#include "Input.hpp"
#include "Reader.hpp"

template <typename Matrix>
Matrix Input<Matrix>::inputer(){
    bool FileNotFound = 1;
    
    std::string format;
    std::ifstream SourceFile;
    std::istringstream SourceCL;
    while(FileNotFound){
        std::cout<<"Input file format(\".txt\", \".csv\", CommandLine(\"CL\")): " << "\n";
        std::cin>> format;
        std::string filename;
        
        if (format == ".txt"||format==".csv"){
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
    Matrix A;
    char DecimalDelim;
    std::cout<<"Choose decimal deliminator \".\",\",\": ";
    std::cin>>DecimalDelim;
    
    char MatrixDelim;
    if(format == "CL"){
        std::cout<<"Choose matrix row deliminator \"\"],\")\": ";
        std::cin>>MatrixDelim;
        Reader<Matrix> reader;
        A = reader.read(SourceCL, DecimalDelim, MatrixDelim);
        }
    else{
        Reader<Matrix> reader;
        A = reader.read(SourceFile, DecimalDelim, MatrixDelim);
        }
    std::cout<<"The read " << A.cols()<< "x"<< A.cols()<< " matrix is:"<< "\n"<< A<<"\n";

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

    std::string target;
    std::cout<<"Desired eigenvalue (\"all\", \"largest\", \"smallest\", k_th(\"1\")): "<<"\n";
    std::cin>>target;
    std::cout<<"Choose desired solver (\"QR\", \"Power\", \"Inverse_Power\",)";
    std::string solver;
    std::cin>>solver;

    return A;
    
}
extern template class Input<Eigen::MatrixXd>;
extern template class Input<Eigen::MatrixXcd>;

