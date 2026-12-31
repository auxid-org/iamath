add_library(iamath STATIC
    cpp/iamath.cpp
)

target_sources(iamath
    PUBLIC FILE_SET project_modules TYPE CXX_MODULES
        BASE_DIRS "${CMAKE_CURRENT_LIST_DIR}/modules"
        FILES
            modules/iamath.cppm
)

target_link_libraries(iamath PUBLIC libauxid)
set_target_properties(iamath PROPERTIES CXX_SCAN_FOR_MODULES ON)

# The C API as a shared library, with everything inside. Programs of any C or C++ compiler can use it.
if(iamath_BUILD_SHARED_C AND NOT EMSCRIPTEN)
    set(header "${CMAKE_CURRENT_LIST_DIR}/../include/iamath/iamath.h")
    file(STRINGS "${header}" version_lines REGEX "#define IAMATH_VERSION_(MAJOR|MINOR|PATCH) [0-9]+")
    string(REGEX MATCHALL "[0-9]+" version "${version_lines}")
    list(JOIN version "." version)

    auxid_add_c_library(iamath_shared
        NAME iamath
        PREFIX iamath_
        VERSION ${version}
        SOURCES cpp/iamath_c.cpp
        INCLUDE_DIR "${CMAKE_CURRENT_LIST_DIR}/../include"
        HEADERS iamath/iamath.h iamath/iamath.hpp
        LINK iamath libauxid
    )
endif()
