cmake_minimum_required(VERSION 3.10)

project(CryptoExchangeSimulator)

# Set the C++ standard to C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create an 'include' directory for our header-only libraries
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Add the main executable
add_executable(exchange main.cpp auth.cpp market.cpp ui.cpp trading.cpp)

# Tell CMake to look for header files in the 'include' directory
target_include_directories(exchange PRIVATE include)
