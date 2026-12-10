cmake_minimum_required(VERSION 3.15)
project(lab3_oop CXX)
set(CMAKE_CXX_STANDARD 17)

include_directories(include)

file(GLOB SRC_FILES src/*.cpp)
file(GLOB TEST_FILES tests/*.cpp)

add_library(structures STATIC ${SRC_FILES})

find_package(GTest REQUIRED)
add_executable(run_tests
  tests/test_array.cpp tests/test_singly_list.cpp tests/test_doubly_list.cpp
  tests/test_stack.cpp tests/test_queue.cpp tests/test_bst.cpp tests/test_hashtable.cpp
  src/Array.cpp src/SinglyList.cpp src/DoublyList.cpp src/Stack.cpp
  src/Queue.cpp src/BST.cpp src/HashTable.cpp)
target_link_libraries(run_tests gtest gtest_main)
target_include_directories(run_tests PRIVATE include)
target_link_libraries(run_tests structures GTest::gtest GTest::gtest_main pthread)

enable_testing()
add_test(NAME AllTests COMMAND run_tests)