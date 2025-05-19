project(tests)

# Automatically find all .cpp files directly in this directory
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS *.cpp)

foreach(TEST_FILE IN LISTS TEST_SOURCES)
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)

    add_executable(${TEST_NAME} ${TEST_FILE})
    target_link_libraries(${TEST_NAME} PRIVATE geneticAlgorithm circuitSimulator)
    target_include_directories(${TEST_NAME} PRIVATE ../include)

    set_target_properties(${TEST_NAME} PROPERTIES
        CXX_STANDARD 17
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/bin")

    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()

add_test(NAME executable COMMAND Circuit_Optimizer)

# add_executable(test_simulator
#     test_simulator.cpp
#     ../src/CSimulator.cpp
#     ../src/CCircuit.cpp
#     ../src/CUnit.cpp
#     ../src/Config.cpp      
# )
# target_include_directories(test_simulator PRIVATE ../include)