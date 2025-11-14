cmake_minimum_required(VERSION 3.10)
project(5_lab)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(${CMAKE_PROJECT_NAME}_lib 
    src/custom_allocator.cpp
)
target_include_directories(${CMAKE_PROJECT_NAME}_lib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(${CMAKE_PROJECT_NAME}_exe main.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME}_exe PRIVATE ${CMAKE_PROJECT_NAME}_lib)


enable_testing()
add_executable(${CMAKE_PROJECT_NAME}_tests tests/gtest.cpp)
target_link_libraries(${CMAKE_PROJECT_NAME}_tests PRIVATE ${CMAKE_PROJECT_NAME}_lib gtest_main)

add_test(NAME QueueTests COMMAND ${CMAKE_PROJECT_NAME}_tests)
