cmake_minimum_required(VERSION 3.10)
project(EigenvalueSolver)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        Eigen
        GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
        GIT_SHALLOW TRUE    # avoids .git directory
        GIT_PROGRESS TRUE
)

FetchContent_MakeAvailable(Eigen)

add_subdirectory(src)
add_subdirectory(test)
