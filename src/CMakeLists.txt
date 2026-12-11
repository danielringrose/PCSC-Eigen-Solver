add_subdirectory(methods)

add_library(Reader
        reader/Input.cpp
        reader/Reader.cpp)

target_include_directories(Reader PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/reader)

target_link_libraries(Reader
        PUBLIC
        Eigen3::Eigen
        SolverMethods)

add_executable(eigen_solver main.cpp)
target_link_libraries(eigen_solver PRIVATE Reader SolverMethods)