include(GoogleTest)

add_executable(system_test SystemTests.cpp)
target_link_libraries(system_test
        PRIVATE
        GTest::gtest_main)

add_executable(input_test InputTests.cpp)
target_link_libraries(input_test PRIVATE GTest::gtest_main Reader)

add_executable(reader_test ReaderTests.cpp)
target_link_libraries(reader_test PRIVATE GTest::gtest_main Reader)

add_executable(power_method_test PowerMethodTests.cpp)
target_link_libraries(power_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(inv_power_shift_method_test InvPowerShiftMethodTests.cpp)
target_link_libraries(inv_power_shift_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(qr_decomposition_test QRDecompositionTests.cpp)
target_link_libraries(qr_decomposition_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(qr_method_test QRTests.cpp)
target_link_libraries(qr_method_test PRIVATE GTest::gtest_main SolverMethods Reader)

add_executable(make_solver_test MakeSolverTests.cpp)
target_link_libraries(make_solver_test PRIVATE GTest::gtest_main Reader)

add_executable(output_test OutputTests.cpp)
target_link_libraries(output_test PRIVATE GTest::gtest_main Reader)

gtest_discover_tests(system_test)
gtest_discover_tests(input_test)
gtest_discover_tests(reader_test)
gtest_discover_tests(power_method_test)
gtest_discover_tests(inv_power_shift_method_test)
gtest_discover_tests(qr_decomposition_test)
gtest_discover_tests(qr_method_test)
gtest_discover_tests(make_solver_test)
gtest_discover_tests(output_test)