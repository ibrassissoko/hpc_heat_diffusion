add_executable(test_grid test_grid.cpp)
target_link_libraries(test_grid PRIVATE heat_core)

add_executable(test_boundary test_boundary.cpp)
target_link_libraries(test_boundary PRIVATE heat_core)

add_executable(test_validation test_validation.cpp)
target_link_libraries(test_validation PRIVATE heat_core)

add_executable(test_small_reference test_small_reference.cpp)
target_link_libraries(test_small_reference PRIVATE heat_core)

add_test(NAME test_grid COMMAND test_grid)
add_test(NAME test_boundary COMMAND test_boundary)
add_test(NAME test_validation COMMAND test_validation)
add_test(NAME test_small_reference COMMAND test_small_reference)
