cmake_minimum_required(VERSION 3.10)
project(eigen-solver)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        Eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_SHALLOW TRUE    # avoids .git directory
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(Eigen)

include_directories(${eigen_SOURCE_DIR})
add_executable(main main.cpp)
