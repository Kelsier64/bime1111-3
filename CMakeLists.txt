cmake_minimum_required(VERSION 3.16)
project(FoodPandaKiosk LANGUAGES CXX)

# The rules allow up to C++23; C++17 keeps the TA's build the same as HW5's.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)   # -std=c++17, not gnu++17: no compiler extensions

if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8)
else()
    add_compile_options(-Wall -Wextra -pedantic-errors)
endif()

# The product: standard library only, no gtest.
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS lib/Core/*.cpp)
add_library(Core STATIC ${CORE_SOURCES})
target_include_directories(Core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/lib/Core
)

add_executable(main tools/cli/main.cpp)
target_link_libraries(main PRIVATE Core)
if(MINGW)
    # Link the C++ runtime in, so main.exe does not crash when another
    # libstdc++-6.dll comes first on PATH (see the Makefile).
    target_link_options(main PRIVATE -static)
endif()

# Unit tests (gtest is allowed for tests only). Skipped when gtest is not installed.
option(BUILD_TESTS "Build the gtest unit tests" ON)
if(BUILD_TESTS)
    find_package(GTest QUIET)
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
    if(GTest_FOUND AND NOT TEST_SOURCES)
        message(STATUS "No tests in tests/ yet: unit tests are skipped")
    elseif(GTest_FOUND)
        enable_testing()
        add_executable(unit_tests ${TEST_SOURCES})
        if(TARGET GTest::gtest_main)
            target_link_libraries(unit_tests PRIVATE Core GTest::gtest_main)
        else()
            target_link_libraries(unit_tests PRIVATE Core GTest::Main)
        endif()
        include(GoogleTest)
        gtest_discover_tests(unit_tests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    else()
        message(STATUS "gtest not found: unit tests are skipped")
    endif()
endif()
