set(EXERCISE_TARGETS)

function(add_exercise target category)
    add_executable(${target} ${category}/${target}.cpp)
    set_target_properties(${target} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/exercises")
    target_compile_features(${target} PRIVATE cxx_std_17)
    lab_warnings(${target})
    set(EXERCISE_TARGETS "${EXERCISE_TARGETS};${target}" PARENT_SCOPE)
endfunction()

foreach(target IN ITEMS topological_sorting bridges articulation_points
                        graph_condensation edge_biconnectivity_components)
    add_exercise(${target} graphs)
    target_link_libraries(${target} PRIVATE graph_lab)
endforeach()
add_exercise(bipartite_matching graphs)

foreach(target IN ITEMS rmq rsq alternating_sum max_sum_times_min)
    add_exercise(${target} arrays)
endforeach()

add_exercise(plate_dfa strings)
add_exercise(sort_array sorting)
list(REMOVE_ITEM EXERCISE_TARGETS "")
set(EXERCISE_TARGETS "${EXERCISE_TARGETS}" PARENT_SCOPE)
