#ifndef READER_H
#define READER_H

#include <istream>
#include <Eigen/Dense>

template <typename Matrix>
class Reader{
    public:
    Matrix read(std::istream& source,char DecimalDelim,char MatrixDelim);
};

extern template class Reader<Eigen::MatrixXd>;
extern template class Reader<Eigen::MatrixXcd>;