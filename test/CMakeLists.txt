cmake_minimum_required(VERSION 3.10)

# Set the project name
project(NCCLSEE_Tests)

# Enable testing
find_package(GTest REQUIRED)

# Add all test source files to a variable
set(TEST_NAMES
    EventPoolTest
)

# For each test source file, create an executable
foreach (test_name IN LISTS TEST_NAMES)
    add_executable(${test_name} src/${test_name}.cpp)
    target_include_directories(${test_name} PRIVATE "../")
    target_link_libraries(${test_name} PRIVATE GTest::GTest GTest::Main)
    target_compile_features(${test_name} PRIVATE cxx_std_20)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach ()
