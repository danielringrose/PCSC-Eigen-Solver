/**
 * @file Reader.cpp
 * @brief Implementation of Reader
 */
#include <fstream>
#include <string>
#include <Eigen/Dense>
#include <vector>
#include "Reader.hpp"

/**
 * @brief Reads the matrix from the source stream.
 */

MatrixData Reader::read(std::istream& source,char DecimalDelim,char RowDelim){
    Eigen::MatrixXcd A;
    int RowNum = 0;
    int size;
    bool complex = false;
    std::string line;
    
        while (std::getline(source, line)){
            std::vector<std::complex<double>> row;
            std::string MatrixEntry;
            double imag = 0;
            double real;
            for(char c: line){
                if(std::isdigit(c)|| c == DecimalDelim || c == '-' || c == '+'){
                    MatrixEntry +=c;
                }
                else if(c == RowDelim){
                    if (!MatrixEntry.empty()){
                        std::size_t pos = 0;
                        real = std::stod(MatrixEntry, &pos);
                        if (pos< MatrixEntry.size()){
                            imag = std::stod(MatrixEntry.substr(pos));
                            complex = true;
                        }
                        row.push_back({real,imag});
                        imag = 0;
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
                            complex = true;
                        }
                        row.push_back({real,imag});
                        imag = 0;
                        MatrixEntry.clear();
                        }
                    }
                }
             if (!MatrixEntry.empty()){
                std::size_t pos = 0;
                real = std::stod(MatrixEntry, &pos);
                if (pos < MatrixEntry.size()){
                    imag = std::stod(MatrixEntry.substr(pos));
                    complex = true;
                }
                row.push_back({real,imag});
                imag = 0;
                MatrixEntry.clear();
            }
        if (RowNum == 0){
            size = row.size();
            A.resize(size, size);
            }
        
        else{while (row.size() < size){row.push_back(0);}}
        
        if(!row.empty()){
            for (int i = 0; i<size; i++){
                A(RowNum,i) = row[i];
            }
        }
        RowNum++;
        }

        MatrixData matrix_data{};
        matrix_data.matrix = A;
        matrix_data.is_complex = complex;
        return matrix_data;
        
    }