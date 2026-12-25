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
