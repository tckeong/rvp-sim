cmake_minimum_required(VERSION 3.20)
project(rvp-sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -O2 -g, like the Makefile
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

option(RVP_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

# Everything except main.cpp, shared by the simulator and the tests
file(GLOB CORE_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM CORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(rvp-core STATIC ${CORE_SOURCES})
target_include_directories(rvp-core PUBLIC include)
target_compile_options(rvp-core PUBLIC -Wall -Wextra -Wpedantic)

if(RVP_SANITIZE)
    target_compile_options(rvp-core PUBLIC
        -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
    target_link_options(rvp-core PUBLIC -fsanitize=address,undefined)
endif()

add_executable(rvp-sim src/main.cpp)
target_link_libraries(rvp-sim PRIVATE rvp-core)

include(CTest)
if(BUILD_TESTING)
    # Each test_*.cpp in tests/ or a subfolder has its own main() and becomes one CTest test
    file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS tests/test_*.cpp)

    foreach(test_source IN LISTS TEST_SOURCES)
        get_filename_component(test_name ${test_source} NAME_WE)

        add_executable(${test_name} ${test_source})
        target_link_libraries(${test_name} PRIVATE rvp-core)
        # Lets tests in subfolders include test_common.hpp
        target_include_directories(${test_name} PRIVATE tests)
        # Optimized build types define NDEBUG, which would remove every assert()
        target_compile_options(${test_name} PRIVATE -UNDEBUG)

        add_test(NAME ${test_name} COMMAND ${test_name})
        set_tests_properties(${test_name} PROPERTIES TIMEOUT 30)
    endforeach()
endif()
