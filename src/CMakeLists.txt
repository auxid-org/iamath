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
