cmake_minimum_required(VERSION 3.16)
project(ObsidianMC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch external libraries
include(cmake/FetchDependencies.cmake)

# Global include paths
include_directories(Core/include)

# Add subprojects
add_subdirectory(Core)
add_subdirectory(Server)
add_subdirectory(Client)
add_subdirectory(Standalone)
add_subdirectory(tests)
