include(GoogleTest)

add_executable(system_test tests.cpp)
target_link_libraries(system_test
        PRIVATE
        GTest::gtest_main)

add_executable(power_method_test PowerMethodTests.cpp)
target_link_libraries(power_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(inv_power_shift_method_test InvPowerShiftMethodTests.cpp)
target_link_libraries(inv_power_shift_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(qr_decomposition_test QRDecompositionTest.cpp)
target_link_libraries(qr_decomposition_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(qr_method_test QRTests.cpp)
target_link_libraries(qr_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

gtest_discover_tests(system_test)
gtest_discover_tests(power_method_test)
gtest_discover_tests(inv_power_shift_method_test)
gtest_discover_tests(qr_decomposition_test)
gtest_discover_tests(qr_method_test)