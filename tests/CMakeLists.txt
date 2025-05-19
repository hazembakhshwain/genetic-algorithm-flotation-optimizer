project(tests)

list(APPEND Tests test_circuit_simulator
                  test_genetic_algorithm
                  test_validity_checker)

foreach(TEST IN LISTS Tests)
    add_executable(${TEST} ${TEST}.cpp)
    target_link_libraries(${TEST} geneticAlgorithm circuitSimulator)
    target_include_directories(${TEST} PRIVATE ../includes)
    set_target_properties(${TEST} PROPERTIES
        CXX_STANDARD 17
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/bin")
    add_test(NAME ${TEST} COMMAND ${TEST})
endforeach()

add_test(NAME executable COMMAND Circuit_Optimizer)

add_executable(test_unit test_unit.cpp ../src/CUnit.cpp)
target_include_directories(test_unit PRIVATE ../include)

add_executable(test_circuit test_circuit.cpp ../src/CCircuit.cpp ../src/CUnit.cpp)
target_include_directories(test_circuit PRIVATE ../include)

add_executable(test_simulator test_simulator.cpp ../src/CSimulator.cpp ../src/CCircuit.cpp ../src/CUnit.cpp)
target_include_directories(test_simulator PRIVATE ../include)