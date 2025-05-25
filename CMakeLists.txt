cmake_minimum_required(VERSION 3.20)
project(jwt-cpp-pkcs11)

option(WITHOUT_TESTS "Disables unit tests" OFF)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenSSL REQUIRED)

add_library(jwt-pkcs11 src/jwt-pkcs11/rsa.cpp)
target_include_directories(jwt-pkcs11 PUBLIC include)
target_link_libraries(jwt-pkcs11 PUBLIC OpenSSL::Crypto)

if(NOT(WITHOUT_TESTS))

enable_testing()
include (CTest)

find_package(GTest REQUIRED)
include (GoogleTest)

add_executable(alltests
    test-src/test_jwt.cpp)
target_link_libraries(alltests PRIVATE jwt-pkcs11 GTest::gtest GTest::gtest_main)
gtest_discover_tests(alltests)

endif()