cmake_minimum_required(VERSION 3.16)

project(TrafficSim
    VERSION 0.1.0
    DESCRIPTION "Single-lane traffic simulation using the Intelligent Driver Model"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(TRAFFICSIM_BUILD_TESTS "Build the GoogleTest unit tests" ON)
option(TRAFFICSIM_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# ---- Library ---------------------------------------------------------------
add_library(trafficsim
    src/vehicle.cpp
    src/traffic_light.cpp
    src/simulation.cpp)
add_library(TrafficSim::trafficsim ALIAS trafficsim)

target_include_directories(trafficsim PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

if(MSVC)
    target_compile_options(trafficsim PRIVATE /W4)
    if(TRAFFICSIM_WARNINGS_AS_ERRORS)
        target_compile_options(trafficsim PRIVATE /WX)
    endif()
else()
    target_compile_options(trafficsim PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
    if(TRAFFICSIM_WARNINGS_AS_ERRORS)
        target_compile_options(trafficsim PRIVATE -Werror)
    endif()
endif()

# ---- Executable ------------------------------------------------------------
add_executable(trafficsim_cli app/main.cpp)
set_target_properties(trafficsim_cli PROPERTIES OUTPUT_NAME trafficsim)
target_link_libraries(trafficsim_cli PRIVATE trafficsim)

# ---- Install ---------------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS trafficsim trafficsim_cli
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

# ---- Tests -----------------------------------------------------------------
if(TRAFFICSIM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
