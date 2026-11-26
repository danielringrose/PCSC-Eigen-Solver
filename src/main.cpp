#include <iostream>

int main(int argc, char* argv[])
{

    Input input;
    input.readCommandLineArguments(argc, argv);

    Reader reader;
    Matrix matrix = reader.readMatrix(input.matrixPath);

    input.setMatrix(matrix);

    SolverChoose choose_solver;

    Solver* solver = choose_solver.chooseSolver(input, A);

    Result result = *solver.solve();

    Output output = Output(input, result);

    return 0;
}

