cmake_minimum_required(VERSION 3.16)

project(sis
    VERSION 0.2.0
    DESCRIPTION "Student Information System (C++ CLI + PostgreSQL)"
    LANGUAGES CXX)

# libpqxx 7.x requires C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Core library: everything except main(). Unit tests (Week 3) link against it.
add_library(sis_core
    src/config.cpp
    src/database.cpp
    src/logger.cpp)
target_include_directories(sis_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)
target_compile_options(sis_core PRIVATE -Wall -Wextra -Wpedantic)

# CLI executable
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)
target_compile_definitions(sis PRIVATE SIS_VERSION="${PROJECT_VERSION}")
target_compile_options(sis PRIVATE -Wall -Wextra -Wpedantic)

install(TARGETS sis RUNTIME DESTINATION bin)
