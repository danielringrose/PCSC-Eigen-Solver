cmake_minimum_required(VERSION 3.14)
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

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_subdirectory(src)
add_subdirectory(test)

find_package(Doxygen)
if(DOXYGEN_FOUND)
    doxygen_add_docs(doc
        ${PROJECT_SOURCE_DIR}/src
        COMMENT "Generating API documentation with Doxygen")
else()
    message(STATUS "Doxygen not found: 'doc' target not available")
endif()