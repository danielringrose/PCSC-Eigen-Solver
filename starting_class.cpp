#include <iostream>
#include <Eigen/Dense>


class Input{
    public:
    Eigen::MatrixXd A;

    enum Target{
        Largest_eig_val
        Smallest_eig_val
        All_eig_val
        kth_eig_val
    }

    Target target;

    double shift_value;
    double tolerance;
    int max_iterations;

    void type_checker(Eigen::MatrixXd A)
}

class Result{
    public:
        double eigenvalue;
        Eigen::VectorXd eigenvector;
        int convergence_count;
        std::vector<double> convergence_history;
}


class Power_method
    protected:
        Input input;
        virtual Eigen::VectorXd method_operation(Eigen::VectorXd x);
    public:
        Result solve();

class Shifted_power_method(Power_method){
    protected:
        Eigen::VectorXd method_operation(Eigen::VectorXd x);
}
    

class Inverse_power_method(Power_method)
    private:
        Eigen::PartialPivLU<Eigen::MatrixXd> lu;
    protected:
         Eigen::VectorXd method_operation(Eigen::VectorXd x);

class Inverse_shifted_power_method(Power_method)
    private:
        Eigen::PartialPivLU<Eigen::MatrixXd> lu;
    protected:
        Eigen::VectorXd method_operation(Eigen::VectorXd x);

class QR_method


class Output
    public void print(Result r);