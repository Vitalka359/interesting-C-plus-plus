find_package(Python3 3.8 REQUIRED COMPONENTS Interpreter)

add_executable(graph_tests graph_tests.cpp)
target_link_libraries(graph_tests PRIVATE graph_lab)
lab_warnings(graph_tests)
add_test(NAME graph_algorithms COMMAND graph_tests)
set_tests_properties(graph_algorithms PROPERTIES LABELS "library;graphs" TIMEOUT 30)

add_test(NAME shortest_path_demo COMMAND graph_demo)
set_tests_properties(shortest_path_demo PROPERTIES LABELS demo
    PASS_REGULAR_EXPRESSION "Shortest route: A -> C -> B -> D -> E [(]cost 7[)]")

foreach(task IN LISTS EXERCISE_TARGETS)
    file(GLOB inputs CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/${task}/*.in")
    file(GLOB outputs CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/${task}/*.out")
    list(LENGTH inputs input_count)
    list(LENGTH outputs output_count)
    if(input_count LESS 3 OR NOT input_count EQUAL output_count)
        message(FATAL_ERROR "${task} needs at least three paired .in/.out fixtures")
    endif()
    foreach(input IN LISTS inputs)
        get_filename_component(case_name "${input}" NAME_WE)
        set(expected "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/${task}/${case_name}.out")
        if(NOT EXISTS "${expected}")
            message(FATAL_ERROR "Missing expected output for ${task}/${case_name}")
        endif()
        add_test(NAME "exercise.${task}.${case_name}"
                 COMMAND Python3::Interpreter -B "${CMAKE_CURRENT_SOURCE_DIR}/run_case.py"
                         "$<TARGET_FILE:${task}>" "${task}" "${input}" "${expected}")
        set_tests_properties("exercise.${task}.${case_name}" PROPERTIES LABELS "exercise;${task}" TIMEOUT 15)
    endforeach()
    add_test(NAME "oracle.${task}" COMMAND Python3::Interpreter -B
             "${CMAKE_CURRENT_SOURCE_DIR}/check_generated.py" "$<TARGET_FILE:${task}>" "${task}")
    set_tests_properties("oracle.${task}" PROPERTIES LABELS "oracle;${task}" TIMEOUT 45)
endforeach()
