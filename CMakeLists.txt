cmake_minimum_required(VERSION 3.10)

# set the project name
project(Genetic_Algorithm)

# set the include path
include_directories(include)

# Add optimization flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")

# add the main code
add_subdirectory(src)

# add the tests
# OpenMP support
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()

include(CTest)
enable_testing()
add_subdirectory(tests)
