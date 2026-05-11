find_package(GTest CONFIG REQUIRED)

add_executable(pebble.bump_allocator.tests)
target_sources(pebble.bump_allocator.tests
  PRIVATE
    pebble/allocators/bump_allocator.test.cpp
)
target_link_libraries(pebble.bump_allocator.tests 
  PRIVATE pebble.bump_allocator GTest::gtest_main
)

add_executable(pebble.free_list_allocator.tests)
target_sources(pebble.free_list_allocator.tests
  PRIVATE
    pebble/allocators/free_list_allocator.test.cpp
)
target_link_libraries(pebble.free_list_allocator.tests 
  PRIVATE pebble.free_list_allocator GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(pebble.bump_allocator.tests)
gtest_discover_tests(pebble.free_list_allocator.tests)
