add_executable(test tests.cpp)
target_link_libraries(test
        PRIVATE
        GTest::gtest_main)

add_executable(power_method_test PowerMethodTests.cpp)
target_link_libraries(power_method_test
        PRIVATE
        GTest::gtest_main
        PowerMethod)
