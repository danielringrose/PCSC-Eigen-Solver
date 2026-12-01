add_library(PowerMethod PowerMethod.cpp)

target_include_directories(PowerMethod PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(PowerMethod PUBLIC Eigen3::Eigen)