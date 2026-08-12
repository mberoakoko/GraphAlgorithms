cmake_minimum_required(VERSION 4.3)
project(GraphAlgorithms
        VERSION 1.0.0
        DESCRIPTION "Computational visual art using C++20 Modules and SFML 3"
        LANGUAGES CXX
)

# Modules require C++20 or C++23
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ------------------------------------------------------------------------------
# Dependency Resolution (SFML 3)
# ------------------------------------------------------------------------------
find_package(SFML 3.0 QUIET COMPONENTS graphics window system)

if(NOT SFML_FOUND)
    message(STATUS "SFML 3.0 not found locally. Fetching...")
    include(FetchContent)
    FetchContent_Declare(
            SFML
            GIT_REPOSITORY https://github.com/SFML/SFML.git
            GIT_TAG        3.0.0
    )
    FetchContent_MakeAvailable(SFML)
endif()

# ------------------------------------------------------------------------------
# Target Setup with C++20 Modules
# ------------------------------------------------------------------------------
add_executable(GraphAlgorithms
        main.cpp)

# Add regular source files AND module interface units
target_sources(GraphAlgorithms
        PRIVATE
        main.cpp

        # Declare C++20 Module Interface units (.cppm or .ixx)
        PUBLIC
        FILE_SET CXX_MODULES FILES
        src/Graph.cppm
#        src/Renderer.cppm
)

# Link SFML libraries
target_link_libraries(GraphAlgorithms PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
)

# Compiler Warning Flags
if(MSVC)
    target_compile_options(GraphAlgorithms PRIVATE /W4 /permissive-)
else()
    target_compile_options(GraphAlgorithms PRIVATE -Wall -Wextra -Wpedantic)
endif()