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
    int size = 0;
    bool complex = false;
    std::string line;

    auto storeRow = [&](std::vector<std::complex<double>>& row) {
        if (row.empty()) {return;}
        if (RowNum == 0) {
            size = row.size();
            A.resize(size, size);
        }
        if (static_cast<int>(row.size()) != size) {
            throw std::invalid_argument("Row " + std::to_string(RowNum + 1) + " has "
                + std::to_string(row.size()) + " entries, expected " + std::to_string(size) + ".");
        }
        if (RowNum >= size) {
            throw std::invalid_argument("Matrix has more rows than columns (" + std::to_string(size)
                + "), it must be square.");
        }
        for (int i = 0; i < size; i++) {
            A(RowNum, i) = row[i];
        }
        row.clear();
        RowNum++;
    };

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
                    storeRow(row);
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
        storeRow(row);
        }

        if (RowNum != size) {
            throw std::invalid_argument("Matrix has " + std::to_string(RowNum) + " rows and "
                + std::to_string(size) + " columns, it must be square.");
        }

        MatrixData matrix_data{};
        matrix_data.matrix = A;
        matrix_data.is_complex = complex;
        return matrix_data;

    }