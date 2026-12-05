#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>
#include "Reader.hpp"

template <typename Matrix>
Matrix Reader<Matrix>::read(std::istream& source,char DecimalDelim,char MatrixDelim){
    Matrix A;
    int RowNum = 0;
    int size;
    std::string line;
    
        while (std::getline(source, line)){
            std::vector<std::complex<double>> row;
            std::string MatrixEntry;
            double imag = 0;
            double real;
            std::cout<<line;
            for(char c: line){
                if(std::isdigit(c)|| c == DecimalDelim || c == '-' || c == '+'){
                    MatrixEntry +=c;
                }
                else if(c == MatrixDelim){
                    if (!MatrixEntry.empty()){
                        std::size_t pos = 0;
                        real = std::stod(MatrixEntry, &pos);
                        if (pos< MatrixEntry.size()){
                            imag = std::stod(MatrixEntry.substr(pos));
                        }
                        row.push_back({real,imag});
                        MatrixEntry.clear();
                        }
                    if (RowNum == 0){
                        size = row.size();
                        A.resize(size, size);
                        }
                    for (int i = 0; i<size; i++){
                        A(RowNum,i) = row[i];
                        }
                    row.clear();
                    RowNum++;
                    }
                else{
                    if (!MatrixEntry.empty()){
                        std::size_t pos = 0;
                        real = std::stod(MatrixEntry, &pos);
                        if (pos< MatrixEntry.size()){
                            imag = std::stod(MatrixEntry.substr(pos));
                        }
                        row.push_back({real,imag});
                        MatrixEntry.clear();
                        }
                    }
                }
            MatrixEntry.clear();
        if (RowNum == 0){
            size = row.size();
            A.resize(size, size);
            }
        if(!row.empty()){
            for (int i = 0; i<size; i++){
            A(RowNum,i) = row[i];
            }
        }
        RowNum++;
        }
        return A;
        
    }

extern template class Reader<Eigen::MatrixXd>;
extern template class Reader<Eigen::MatrixXcd>;