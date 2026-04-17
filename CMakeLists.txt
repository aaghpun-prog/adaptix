cmake_minimum_required(VERSION 3.14)
project(Adaptix CXX)

# Use C++17 at a minimum
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add Include Directories
include_directories(include)

# Create executable
add_executable(adaptix_demo src/main.cpp)

# Optional: Add testing if needed later
# enable_testing()
# add_executable(adaptix_tests src/test.cpp)
