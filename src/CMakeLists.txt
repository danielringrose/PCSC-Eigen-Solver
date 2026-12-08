add_subdirectory(methods)

add_executable(eigen_solver main.cpp reader/Input.cpp
        reader/Reader.cpp)

target_include_directories(eigen_solver PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/reader)

target_link_libraries(eigen_solver
        PRIVATE
        Eigen3::Eigen
        SolverMethods)
