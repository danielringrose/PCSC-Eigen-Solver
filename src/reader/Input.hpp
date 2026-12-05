#ifndef INPUT_H
#define INPUT_H

#include <Eigen/Dense>

template <typename Matrix>
class Input{
    public:
    Matrix inputer();
};

extern template class Input<Eigen::MatrixXd>;
extern template class Input<Eigen::MatrixXcd>;