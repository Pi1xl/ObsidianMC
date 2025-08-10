cmake_minimum_required(VERSION 3.16)
project(ObsidianMC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch external libraries
include(cmake/FetchDependencies.cmake)

# Global include paths
include_directories(src/Core/include)

# Add subprojects
add_subdirectory(src/Core)
add_subdirectory(src/Render)
add_subdirectory(src/Server)
add_subdirectory(src/Client)
add_subdirectory(src/Standalone)
add_subdirectory(src/tests)
