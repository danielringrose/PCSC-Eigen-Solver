add_executable(test tests.cpp)
target_link_libraries(test
        PRIVATE
        GTest::gtest_main)

add_executable(power_method_test PowerMethodTests.cpp)
target_link_libraries(power_method_test
        PRIVATE
        GTest::gtest_main
        PowerMethod)

add_executable(qr_decomposition_test QRDecompositionTest.cpp)
target_link_libraries(qr_decomposition_test PRIVATE GTest::gtest_main SolverMethods)

add_executable(qr_method_test QRTests.cpp)
target_link_libraries(qr_method_test PRIVATE GTest::gtest_main SolverMethods)