add_library(SolverMethods
        EigenSolver.cpp
        VectorIterationMethod.cpp
        PowerMethod.cpp
        InvPowerShiftMethod.cpp
        QRMethod.cpp
        QRDecomposition.cpp
        QRIterationMethod.cpp)

target_include_directories(SolverMethods
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../result)

target_link_libraries(SolverMethods PUBLIC Eigen3::Eigen)