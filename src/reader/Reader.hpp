/**
 * @file Reader.hpp
 * @brief Decleration of the Reader class.
 */
#ifndef READER_H
#define READER_H

#include <istream>
#include <Eigen/Dense>

/**
 * @brief Stored matrix as complex and its matrix type.
 */
struct MatrixData {
    Eigen::MatrixXcd matrix;
    bool is_complex;
};

/**
 * @brief Reads the source matrix stream and returns a numerical matrix.
 */

class Reader{
    public:
    /**
     * @param source source matrix stream to be converted.
     * @param DecimalDelim delimiter for decimals in matrix entries.
     * @param RowDelim delimiter for rows for single string matrices.
     * @return Matrix as a complex matrix type and whether it contains imaginary numbers.
     */
    MatrixData read(std::istream& source,char DecimalDelim,char RowDelim);
};

#endif // READER_H