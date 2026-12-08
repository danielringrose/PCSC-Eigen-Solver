add_subdirectory(methods)

add_executable(eigen_solver main.cpp)

target_link_libraries(eigen_solver
        PRIVATE
        Eigen3::Eigen
        SolverMethods)