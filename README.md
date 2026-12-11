# Implementation of numerical methods for eigenvalue computation.

### Authors:
Daniel Ringrose

Nicolas Karmolinski

## Compilation Instructions

In the root of the project directory (```PCSC-Eigen-Solver/```) run:

```
cmake -S . -B build
cmake --build build
```

This creates the main executable under ```PCSC-Eigen-Solver/build/eigen_solver```, as well as various test executables in ```PCSC-Eigen-Solver/test```.

## Typical Program Execution and Usage

The program can be run in two ways:

### 1. Pass all information at the command line

Run:
```
./build/src/eigen_solver <args>
```

where args can be:

- filepath - directory path to your matrix. Any format std::ifstream can read works, but no header, no scientific notation, no commas for decimals, no blank lines, no pure imaginary (e.g. 2i instead of 0 + 2i). Accepts real and complex matrices.
- --target - "**largest**", "**smallest**", "**all**", "**closest**". Determines which eigenvalues you'd like returned specifically.
- --maxit - maximum number of iterations while waiting for convergence, must be positive.
- --tol - tolerance criterion for convergence, must be positive.
- --shift - shift used during the inverse power method with shift (and eventually the deflated qr method with shift). Accepts real and complex shifts: format real numbers as 1.0, for instance, and complex numbers as (re,im) if z = re + (im)i.
- --solver - "**power**", "**inverse**", "**qr**". Allows user to choose which solver they'd like to use specifically out of the implemented options.
Should there but no arguments and just a file path, the default behavior will be to use the QR method to solve for all eigenvalues, using 10000 iteration steps and a tolerance of 1E-8.

### 2. Interactive Inputs at the Command Line

Running:
```
./build/src/eigen_solver
```

with no arguments prompts the user to input the parameters himself. The matrix can either by manually typed in, with a user-specified delimiter, or give the file path. Then, the program prompts for all the other parameters.
Example:

    cmd% ./build/src/eigen_solver                           
    Input format(file path("file"), CommandLine("cl")): cl
    Input Matrix, (ex: "[1,2][3+5i,0]" or "1 2, 4 3+4i"): 1 2+3i, 3.41 4
    Choose decimal deliminator ".",",": .
    ... 

## Features and Tests

Implemented:
- The power method
- The inverse power method with a shift
- The QR method for symmetric matrices

The workflow of the program is as follows:

1. Command line arguments are entered and stored in an `InputData` object.
2. From the inputs, an appropriate `EigenSolver` object is instantiated using `makeSolver()`.
3. `EigenSolver.solve()` runs the relevant eigenvalue-finding algorithm and returns a `Result` object with the eigenvalue(s), eigenvector(s), convergence state, and residuals.
4. An output function prints the eigenvalues to the console.

The workflow is currently being tested as follows:

EigenSolvers - Testing correct results of known matrices, testing lack of convergence on conjugate pairs (power methods), testing proper convergence behavior, testing invalid inputs.

Input - Parse arguments correctly, read matrices properly agnostically of type, ensures proper formatting of inputs if prompted.

Reader - Read matrices correctly, real or complex, space or comma separated.

MakeSolver - Ensure the correct solver object is instantiated with the right parameters, only legal combinations of solver and target allowed

Output - The correct answer is being output, the writeCsv/Residuals files operate properly.

SystemTest - Make sure that, when prompted with a command line command, the console output is correct, testing the correctness of the whole pipeline.

Every test can be run at once:
```
cmake --build build && ctest --test-dir build
```

Disclosure: LLMs were used to generate most of the tests, as the main goal was to be able to correctly evaluate the solver. A number of tests in EigenSolvers were hand-written.

## Documentation

Doxygen was used for API documentation. The html page can be accessed by running:
```
cmake -S . -B build
cmake --build build --target doc

open cmake-build-debug/html/index.html
```

## TODO, future outlook

- Lacking a debug option at the command line which writes results and residuals to files. The write methods are present, but further input parsing to be done, and structures need an extra member.
- Implement power method with shift, shifted QR method with deflation. Current class structure are modular enough to allow for simple implementation of these solvers.
- Implement choice of "furthest" eigenvalue alongside the shifted power method.
- Choice of linear solver in the inverse power method that is tailored to the matrix being studied. Current implementation uses Eigen library's `ColPivHouseholderQR` decomposition, which works well generally but optimizations can be made.
