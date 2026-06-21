enable_testing()

file(GLOB TEST_SOURCES "*.cpp")

add_executable(run_all_tests)
target_sources(run_all_tests PRIVATE ${TEST_SOURCES})
target_link_libraries(run_all_tests PRIVATE gtest_main)
add_test(NAME all_test COMMAND run_all_tests)
