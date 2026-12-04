cmake_minimum_required(VERSION 3.16)
project(MIIT_Task3_Variant5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Library STATIC
    Library/Generator.cpp
    Library/RandomGenerator.cpp
    Library/IStreamGenerator.cpp
    Library/ZeroGenerator.cpp
    Library/ConstantGenerator.cpp
    Library/Matrix.cpp
    Library/Exercise.cpp
    Library/Task1.cpp
    Library/Task2.cpp
)

target_include_directories(Library PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Library)

add_executable(ConsoleApp ConsoleApp/main.cpp)
target_link_libraries(ConsoleApp PRIVATE Library)

add_executable(Tests Tests/Tests.cpp)
target_link_libraries(Tests PRIVATE Library)

enable_testing()
add_test(NAME MatrixTask3Tests COMMAND Tests)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(Library PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(ConsoleApp PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Tests PRIVATE -Wall -Wextra -Wpedantic)
endif()
