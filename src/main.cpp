#include <iostream>
#include <fstream>
#include "Input.hpp"
#include "Reader.hpp"
#include "QRMethod.hpp"
#include "PowerMethod.hpp"
#include "InvPowerShiftMethod.hpp"
#include "MakeSolver.hpp"
#include "Output.hpp"

int main(int argc, char* argv[])
{
    Input input;
    auto input_data = input.inputer(argc, argv);

    std::visit([](const auto& input_data) {
        auto solver = makeSolver(input_data);
        Result result = solver->solve(input_data.A);
        output::printResult(input_data, result);
    }, input_data);
    
    return 0;
}


