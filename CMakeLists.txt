cmake_minimum_required(VERSION 3.10)
project(lab3 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-g -O0 -Wall -Wextra)
else()
    add_compile_options(-O2)
endif()

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

include_directories(
    include
    include/Sequence
    include/Graph
    include/Stack
    # include/Histogram
    include/BinaryTree
    include/Map
    include/SmartPtrs
    include/Utils
)

# add_library(${PROJECT_NAME}_lib
#     src/IntegerInput.cpp
#     src/PathFinders.cpp
# )

add_executable(${PROJECT_NAME}
    src/main.cpp
)

# target_link_libraries(${PROJECT_NAME} ${PROJECT_NAME}_lib)

# option(BUILD_TESTS "Build tests" OFF)

# if(BUILD_TESTS)
#     enable_testing()  

#     add_executable(HistogramTests
#         tests/HistogramTests.cpp
#     )

#     target_link_libraries(HistogramTests 
#         ${PROJECT_NAME}_lib 
#         GTest::gtest_main 
#     )
#     add_test(NAME HistogramTests COMMAND HistogramTests)
    
# endif()