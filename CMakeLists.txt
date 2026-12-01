cmake_minimum_required(VERSION 3.16)

project(VectorForge VERSION 1.0.0 LANGUAGES CXX)

add_library(vectorforge_core
    src/change_log.cpp
    src/distance_metric.cpp
    src/vector_engine.cpp
    src/vector_search.cpp
    src/vector_store.cpp
)

target_include_directories(vectorforge_core PUBLIC include)
target_compile_features(vectorforge_core PUBLIC cxx_std_17)
set_target_properties(vectorforge_core PROPERTIES CXX_EXTENSIONS OFF)

add_executable(vectorforge src/main.cpp)
target_link_libraries(vectorforge PRIVATE vectorforge_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(vectorforge_tests tests/vectorforge_tests.cpp)
    target_link_libraries(vectorforge_tests PRIVATE vectorforge_core)
    add_test(NAME vectorforge_tests COMMAND vectorforge_tests)
endif()

if(MSVC)
    target_compile_options(vectorforge_core PRIVATE /W4 /permissive-)
    target_compile_options(vectorforge PRIVATE /W4 /permissive-)
    if(BUILD_TESTING)
        target_compile_options(vectorforge_tests PRIVATE /W4 /permissive-)
    endif()
else()
    target_compile_options(vectorforge_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(vectorforge PRIVATE -Wall -Wextra -Wpedantic)
    if(BUILD_TESTING)
        target_compile_options(vectorforge_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()
