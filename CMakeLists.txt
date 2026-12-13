cmake_minimum_required(VERSION 3.16)
project(OptionPricer LANGUAGES CXX)

# =============================================================================
# 1. Language standard & tooling
# =============================================================================
set(CMAKE_CXX_STANDARD 17)            # compile as C++17...
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # ...and fail if the compiler can't do it
set(CMAKE_CXX_EXTENSIONS OFF)         # -std=c++17, not -std=gnu++17
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # compile_commands.json for clangd / VSCode

# =============================================================================
# 2. Build type (Debug: -g / Release: -O3 -DNDEBUG)
# =============================================================================
# An empty build type means NO flags at all (neither -O nor -g): default to
# Release. Multi-config generators (Visual Studio, Ninja Multi-Config) pick
# the config at build time, so we leave them alone.
#   cmake -S . -B build/debug   -DCMAKE_BUILD_TYPE=Debug
#   cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# =============================================================================
# 3. Compiler warnings (shared by all our targets)
# =============================================================================
# INTERFACE library: compiles nothing, only carries usage requirements.
# Each of our targets links it PRIVATE, so the flags apply to our own code
# without leaking to consumers of pricer_lib or to third-party code (doctest).
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wpedantic)

# =============================================================================
# 4. Library: the pricer core
# =============================================================================
add_library(pricer_lib STATIC
  src/version.cpp
)
target_include_directories(pricer_lib PUBLIC include)
target_link_libraries(pricer_lib PRIVATE project_warnings)

# =============================================================================
# 5. Application
# =============================================================================
add_executable(pricer_app
  apps/main.cpp
)
target_link_libraries(pricer_app PRIVATE pricer_lib project_warnings)

# =============================================================================
# 6. Tests (doctest, fetched at configure time)
# =============================================================================
include(FetchContent)
FetchContent_Declare(doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG        v2.4.11
)
FetchContent_MakeAvailable(doctest)

enable_testing()

add_executable(pricer_tests
  tests/main.cpp          # doctest's main()
  tests/test_version.cpp
  tests/test_project_name.cpp
)
target_link_libraries(pricer_tests PRIVATE pricer_lib doctest::doctest project_warnings)
add_test(NAME pricer_tests COMMAND pricer_tests)
