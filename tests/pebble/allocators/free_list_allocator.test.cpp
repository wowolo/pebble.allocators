#include "pebble/allocators/free_list_allocator.hpp"

#include <gtest/gtest.h>

TEST(pebble_FreeListAllocator, expect_success_when_multi_int_alloc) {
  pebble::VariableSizeFreeListAllocator alloc{1024};
  int* arr{alloc.alloc<int>(3)};
  for (int i{0}; i < 3; ++i) {
    arr[i] = i;
  }
  for (int i{0}; i < 3; ++i) {
    EXPECT_EQ(arr[i], i);
  }
  EXPECT_EQ(alloc.get_buffer_offset(),
            sizeof(pebble::VariableSizeFreeListAllocator::FreeChunk));
}

TEST(pebble_FreeListAllocator, expect_bad_alloc_when_too_big_buffer_size) {
  pebble::VariableSizeFreeListAllocator alloc{1024};
  constexpr int alloc_size{1000000};
  // expect exception
  EXPECT_THROW(auto _ = alloc.alloc<int>(alloc_size);, std::bad_alloc);
}

TEST(pebble_FreeListAllocator, expect_buffer_pos_for_zero_alloc) {
  pebble::VariableSizeFreeListAllocator alloc{1024};
  EXPECT_EQ(alloc.get_buffer_start(), alloc.raw_alloc(0));
  struct A {
    int a;
    int b;
  };
  auto _{alloc.alloc<A>()};
  EXPECT_EQ(alloc.raw_alloc(0, 2),
            alloc.get_buffer_start() + alloc.get_buffer_offset());
}

TEST(pebble_FreeListAllocator,
     expect_buffer_pos_for_zero_alloc_with_alignment) {
  pebble::VariableSizeFreeListAllocator alloc{1024};
  auto _{alloc.raw_alloc(2, 2)};
  EXPECT_EQ(alloc.get_buffer_offset(),
            sizeof(pebble::VariableSizeFreeListAllocator::FreeChunk));
  EXPECT_EQ(alloc.raw_alloc(0, 4),
            alloc.get_buffer_start() +
                sizeof(pebble::VariableSizeFreeListAllocator::FreeChunk));
  EXPECT_EQ(alloc.get_buffer_offset(),
            sizeof(pebble::VariableSizeFreeListAllocator::FreeChunk));
}

// TODO fix tests
// TODO transfer bump allocator tests
// TODO test dealloc
// note that the last item might require extending the API to allow for more
// reflection <- iterate over free list
