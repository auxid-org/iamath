cmake_minimum_required(VERSION 3.28)

project(iamath)
enable_testing()

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    set(iamath_IS_TOP_LEVEL ON)
else()
    set(iamath_IS_TOP_LEVEL OFF)
endif()

set(iamath_ROOT "${CMAKE_CURRENT_LIST_DIR}" CACHE INTERNAL "")

if(TARGET libauxid)
    message(STATUS "iamath: Using external LibAuxid provided by parent project")
else()
    message(STATUS "iamath: Building standalone, using local LibAuxid submodule")
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/libauxid/CMakeLists.txt")
        message(FATAL_ERROR "LibAuxid submodule missing! Run: git submodule update --init --recursive")
    endif()
    add_subdirectory(libauxid)
endif()

auxid_setup_project()

include(cmake/find_deps.cmake)

option(iamath_BUILD_SHARED_C "Build the C API as a shared library, for programs of any compiler" ${iamath_IS_TOP_LEVEL})

add_subdirectory(src)

option(iamath_BUILD_TESTS "Build unit tests" ${iamath_IS_TOP_LEVEL})
if(iamath_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
