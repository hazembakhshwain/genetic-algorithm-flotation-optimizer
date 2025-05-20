project(tests)

# Automatically find all .cpp files in this directory
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS *.cpp)

configure_file(${CMAKE_SOURCE_DIR}/Config.txt ${CMAKE_BINARY_DIR}/Config.txt COPYONLY)

foreach(TEST_FILE IN LISTS TEST_SOURCES)
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)

    add_executable(${TEST_NAME} ${TEST_FILE})
    target_link_libraries(${TEST_NAME} PRIVATE geneticAlgorithm circuitSimulator)
    target_include_directories(${TEST_NAME} PRIVATE ../include)

    set_target_properties(${TEST_NAME} PROPERTIES
        CXX_STANDARD 17
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests")

    # 🔧 Correct full path to binary for add_test
    add_test(NAME ${TEST_NAME}
             COMMAND ${CMAKE_BINARY_DIR}/tests/${TEST_NAME})
endforeach()

# Add the main program test
add_test(NAME executable
         COMMAND ${CMAKE_BINARY_DIR}/bin/Circuit_Optimizer)

# add_executable(test_simulator
#     test_simulator.cpp
#     ../src/CSimulator.cpp
#     ../src/CCircuit.cpp
#     ../src/CUnit.cpp
#     ../src/Config.cpp      
# )
# target_include_directories(test_simulator PRIVATE ../include)