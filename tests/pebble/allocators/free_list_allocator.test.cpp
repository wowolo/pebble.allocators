#include "pebble/allocators/free_list_allocator.hpp"

#include <gtest/gtest.h>

#include <iostream>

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

TEST(pebble_FreeListAllocator, expect_all_alloc_deallocated_in_reverse_order) {
  pebble::VariableSizeFreeListAllocator alloc{2056};
  auto all1{alloc.alloc<int>(3)};
  auto all2{alloc.alloc<int>(7)};
  auto all3{alloc.alloc<double>(3)};
  auto all4{alloc.alloc<float>(15)};
  auto all5{alloc.alloc<char>(57)};
  alloc.dealloc(all5, 57);
  alloc.dealloc(all4, 15);
  alloc.dealloc(all3, 3);
  alloc.dealloc(all2, 7);
  alloc.dealloc(all1, 3);
  // expect no free chunk list due to full deallocation
  EXPECT_EQ(alloc.get_buffer_offset(), 0);
}

TEST(pebble_FreeListAllocator,
     expect_alloc_fully_deallocated_in_non_reverse_order) {
  pebble::VariableSizeFreeListAllocator alloc{2056};
  auto all1{alloc.alloc<int>(3)};
  auto all2{alloc.alloc<int>(7)};
  auto all3{alloc.alloc<double>(3)};
  auto all4{alloc.alloc<float>(15)};
  auto all5{alloc.alloc<char>(57)};
  EXPECT_EQ(alloc.get_free_list_len(), 0);
  alloc.dealloc(all1, 3);
  EXPECT_EQ(alloc.get_free_list_len(), 1);
  alloc.dealloc(all3, 3);
  EXPECT_EQ(alloc.get_free_list_len(), 2);
  alloc.dealloc(all4, 15);
  EXPECT_EQ(alloc.get_free_list_len(), 2);
  alloc.dealloc(all2, 7);
  EXPECT_EQ(alloc.get_free_list_len(), 1);
  alloc.dealloc(all5, 57);
  // expect no free chunk list due to full deallocation
  EXPECT_EQ(alloc.get_buffer_offset(), 0);
  EXPECT_EQ(alloc.get_free_list_len(), 0);
}
