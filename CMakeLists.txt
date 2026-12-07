cmake_minimum_required(VERSION 3.25)
project(GraphAlgorithmsLab LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

function(lab_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(graph_lab STATIC src/graph.cpp src/connectivity.cpp)
target_include_directories(graph_lab PUBLIC include)
target_compile_features(graph_lab PUBLIC cxx_std_17)
lab_warnings(graph_lab)

add_executable(graph_demo examples/graph_demo.cpp)
target_link_libraries(graph_demo PRIVATE graph_lab)
lab_warnings(graph_demo)

add_executable(graph_benchmark examples/graph_benchmark.cpp)
target_link_libraries(graph_benchmark PRIVATE graph_lab)
lab_warnings(graph_benchmark)

add_subdirectory(exercises)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
