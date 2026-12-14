cmake_minimum_required(VERSION 3.20)
project(vql VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if(MSVC)
  set(VQL_WARNINGS /W4)
else()
  set(VQL_WARNINGS -Wall -Wextra -Wpedantic)
endif()

# Every .cpp under src/ (any depth), except main.cpp, goes into the library.
# CONFIGURE_DEPENDS re-runs the glob on each build, so new files are picked up.
file(GLOB_RECURSE VQL_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM VQL_SOURCES ${PROJECT_SOURCE_DIR}/src/main.cpp)

add_library(vql_core ${VQL_SOURCES})
target_include_directories(vql_core PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(vql_core PRIVATE ${VQL_WARNINGS})

add_executable(vql ${PROJECT_SOURCE_DIR}/src/main.cpp)
target_link_libraries(vql PRIVATE vql_core)
target_compile_options(vql PRIVATE ${VQL_WARNINGS})
