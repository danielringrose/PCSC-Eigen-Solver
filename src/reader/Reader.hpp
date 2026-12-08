#ifndef READER_H
#define READER_H

#include <istream>
#include <Eigen/Dense>


struct MatrixData {
    Eigen::MatrixXcd matrix;
    bool is_complex;
};

class Reader{
    public:
    MatrixData read(std::istream& source,char DecimalDelim,char RowDelim);
};

#endif // READER_H