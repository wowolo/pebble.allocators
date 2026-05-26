cmake_minimum_required(VERSION 4.1)

project(pebble.allocator)

set(CMAKE_CXX_STANDARD 23)

# bump allocator implementation
add_library(pebble.bump_allocator STATIC)
target_sources(pebble.bump_allocator
  PRIVATE
    src/pebble/allocators/bump_allocator.cpp
    src/pebble/allocators/common.cpp
  PUBLIC
  FILE_SET HEADERS
  BASE_DIRS include/
  FILES
    include/pebble/allocators/bump_allocator.hpp
    include/pebble/allocators/allocator_concept.hpp
    include/pebble/allocators/common.hpp
)
set_target_properties(pebble.bump_allocator
  PROPERTIES VERIFY_INTERFACE_HEADER_SETS ON)
# free list allocator implementation
add_library(pebble.free_list_allocator STATIC)
target_sources(pebble.free_list_allocator
  PRIVATE
    src/pebble/allocators/free_list_allocator.cpp
    src/pebble/allocators/common.cpp
  PUBLIC
  FILE_SET HEADERS
  BASE_DIRS include/
  FILES
    include/pebble/allocators/free_list_allocator.hpp
    include/pebble/allocators/allocator_concept.hpp
    include/pebble/allocators/common.hpp
)

enable_testing()
add_subdirectory(tests)
