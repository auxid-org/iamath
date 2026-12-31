set(SRC_FILES
    "cpp/main.cpp"
    "cpp/math_tests.cpp"
)

add_executable(TestSuite ${SRC_FILES})
target_link_libraries(TestSuite PRIVATE libauxid libauxid-test iamath)
set_target_properties(TestSuite PROPERTIES CXX_SCAN_FOR_MODULES ON)
add_test(NAME TestSuite COMMAND TestSuite)

option(iamath_COMPARE "Compare with GLM on random values" OFF)
if(iamath_COMPARE)
    include(FetchContent)
    FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(glm)
    add_executable(CompareGlm compare/glm.cpp)
    target_link_libraries(CompareGlm PRIVATE libauxid iamath glm::glm)
    set_target_properties(CompareGlm PROPERTIES CXX_SCAN_FOR_MODULES ON)
    add_test(NAME CompareGlm COMMAND CompareGlm)
endif()

# The C API and its wrapper against the shared library. tests/consumer does it with other compilers.
if(TARGET iamath_shared)
    add_executable(CApi "c/c_api.c")
    set_target_properties(CApi PROPERTIES C_STANDARD 99 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    add_executable(CppWrapper "c/wrapper.cpp")
    foreach(program IN ITEMS CApi CppWrapper)
        target_link_libraries(${program} PRIVATE iamath_shared)
        target_compile_options(${program} PRIVATE -Wall -Wextra -pedantic -Werror)
        if(WIN32)
            add_custom_command(TARGET ${program} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:${program}> $<TARGET_FILE_DIR:${program}>
                COMMAND_EXPAND_LISTS)
        endif()
        add_test(NAME ${program} COMMAND ${program})
    endforeach()
    if(CMAKE_NM AND NOT WIN32)
        add_test(NAME CApiExports COMMAND ${CMAKE_COMMAND}
            "-DNM=${CMAKE_NM}" "-DLIBRARY=$<TARGET_FILE:iamath_shared>" "-DDYNAMIC=$<$<PLATFORM_ID:Linux>:-D>"
            "-DHEADER=${CMAKE_CURRENT_LIST_DIR}/../include/iamath/iamath.h" -P "${CMAKE_CURRENT_LIST_DIR}/c/exports.cmake")
    endif()
endif()
