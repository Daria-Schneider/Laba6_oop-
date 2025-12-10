cmake_minimum_required(VERSION 3.15)
project(laba6_oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(laba6_oop
    src/main.cpp
    src/npc.cpp
    src/dragon.cpp
    src/frog.cpp
    src/knight.cpp
    src/fight_visitor.cpp
    src/observer.cpp
    src/npc_factory.cpp
)

add_executable(laba6_tests
    tests/test_main.cpp
    tests/test_factory.cpp
    tests/test_npc.cpp
    tests/test_visitor.cpp
    src/npc.cpp
    src/dragon.cpp
    src/frog.cpp
    src/knight.cpp
    src/fight_visitor.cpp
    src/observer.cpp
    src/npc_factory.cpp
)

target_include_directories(laba6_oop PRIVATE include)
target_include_directories(laba6_tests PRIVATE include)

target_link_libraries(laba6_tests PRIVATE gtest_main)

enable_testing()
add_test(NAME Lab6Tests COMMAND laba6_tests)

target_compile_features(laba6_oop PRIVATE cxx_std_17)
target_compile_features(laba6_tests PRIVATE cxx_std_17)

set_target_properties(laba6_oop laba6_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)