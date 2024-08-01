cmake_minimum_required(VERSION 3.10)
project(CppMLToolkit LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add source files
add_library(mltoolkit src/Matrix.cpp src/Matrix.h)

# Add an executable for demonstration
add_executable(mltoolkit_example src/main.cpp)

# Link the library to the example executable
target_link_libraries(mltoolkit_example mltoolkit)

# Set include directories for the example
target_include_directories(mltoolkit_example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
