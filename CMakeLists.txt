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

foreach(judge IN ITEMS topological_sorting bridges articulation_points
                       graph_condensation edge_biconnectivity_components)
    add_executable(${judge} Trees/${judge}.cpp)
    target_link_libraries(${judge} PRIVATE graph_lab)
    lab_warnings(${judge})
endforeach()

include(CTest)
if(BUILD_TESTING)
    add_executable(graph_tests tests/graph_tests.cpp)
    target_link_libraries(graph_tests PRIVATE graph_lab)
    lab_warnings(graph_tests)
    add_test(NAME graph_algorithms COMMAND graph_tests)
    add_test(NAME shortest_path_demo COMMAND graph_demo)
    set_tests_properties(shortest_path_demo PROPERTIES PASS_REGULAR_EXPRESSION
                        "Shortest route: A -> C -> B -> D -> E [(]cost 7[)]")
    foreach(judge IN ITEMS topological_sorting bridges articulation_points
                           graph_condensation edge_biconnectivity_components)
        add_test(NAME judge_${judge} COMMAND ${CMAKE_COMMAND}
                 -DPROGRAM=$<TARGET_FILE:${judge}> -DCASE=${judge}
                 -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/judge_cases.cmake")
    endforeach()
endif()
