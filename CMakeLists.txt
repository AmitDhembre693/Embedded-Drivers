cmake_minimum_required(VERSION 3.16)
project(TLE75620_Host_Demo C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(test_tle75620
    Src/DrvTLE75620.c
    Test/mock_transport.c
    Test/test_tle75620.c
)

target_include_directories(test_tle75620 PRIVATE Inc Test)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_tle75620 PRIVATE
    -Wall
    -Wextra
    -Werror
    -Wpedantic
    -Wconversion
    -Wshadow
)
endif()

enable_testing()
add_test(NAME tle75620_host_test COMMAND test_tle75620)
