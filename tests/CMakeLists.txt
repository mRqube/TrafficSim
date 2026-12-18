include(FetchContent)

# Use an installed GoogleTest when available, otherwise download it.
find_package(GTest 1.12 QUIET)
if(NOT GTest_FOUND)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    # Keep MSVC runtime settings consistent with the parent project.
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(trafficsim_tests
    test_vehicle.cpp
    test_traffic_light.cpp
    test_simulation.cpp)
target_link_libraries(trafficsim_tests PRIVATE trafficsim GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(trafficsim_tests)
