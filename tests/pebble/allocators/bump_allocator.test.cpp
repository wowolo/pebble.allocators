#include "pebble/allocators/bump_allocator.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <new>

#include "gtest/gtest.h"

TEST(pebble_BumpAllocator, expect_success_when_multi_int_alloc) {
  pebble::BumpAllocator alloc{1024};
  // multi int allocation
  int* arr{alloc.alloc<int>(3)};
  for (int i{0}; i < 3; ++i) {
    arr[i] = i;
  }
  for (int i{0}; i < 3; ++i) {
    EXPECT_EQ(arr[i], i);
  }
  EXPECT_EQ(alloc.get_buffer_offset(), sizeof(int) * 3);
}

TEST(pebble_BumpAllocator, expect_bad_alloc_when_too_big_buffer_size) {
  pebble::BumpAllocator alloc{1024};
  constexpr int alloc_size{1000000};
  // expect exception
  EXPECT_THROW(auto _ = alloc.alloc<int>(alloc_size);, std::bad_alloc);
}

TEST(pebble_BumpAllocator, expect_assert_error_when_alignment_not_power_2) {
  pebble::BumpAllocator alloc{1024};
  // expect assertion due to alignment = 1
  ASSERT_DEATH(auto _ = alloc.raw_alloc(3, 1),
               "expect alignment to be a power of two");
  // expect assertion due to alignment = 3
  ASSERT_DEATH(auto _ = alloc.raw_alloc(3, 3),
               "expect alignment to be a power of two");
}

TEST(pebble_BumpAllocator, expect_buffer_pos_for_zero_alloc) {
  pebble::BumpAllocator alloc{1024};
  EXPECT_EQ(alloc.get_buffer_start(), alloc.raw_alloc(0));
  struct A {
    int a;
    int b;
  };
  auto _{alloc.alloc<A>()};
  EXPECT_EQ(alloc.raw_alloc(0, 2),
            alloc.get_buffer_start() + alloc.get_buffer_offset());
}

TEST(pebble_BumpAllocator, expect_buffer_pos_for_zero_alloc_with_alignment) {
  pebble::BumpAllocator alloc{1024};
  auto _{alloc.raw_alloc(2, 2)};
  EXPECT_EQ(alloc.get_buffer_offset(), 2);
  EXPECT_EQ(alloc.raw_alloc(0, 4), alloc.get_buffer_start() + 4);
  EXPECT_EQ(alloc.get_buffer_offset(), 4);
}

TEST(pebble_BumpAllocator, expect_alignment_respected) {
  pebble::BumpAllocator alloc{1024};
  struct alignas(2) CustomAlignment {
    char a;
    char b;
    char c;
  };
  // expect alloc to have one padding so offset 4
  [[maybe_unused]] auto a{alloc.alloc<CustomAlignment>(1)};
  EXPECT_EQ(alloc.get_buffer_offset(), 4);
  // expect alloc to have one padding so offset 122
  [[maybe_unused]] auto b{alloc.alloc<CustomAlignment>(2)};
  EXPECT_EQ(alloc.get_buffer_offset(), 12);
}

TEST(pebble_BumpAllocator, expect_scoped_allocation_reset) {
  pebble::BumpAllocator alloc{1024};
  std::size_t pos{0};
  {
    [[maybe_unused]] auto _1{
        alloc.raw_alloc(10)};         // advance buffer pos before alloc guard
    pos = alloc.get_buffer_offset();  // get buffer pos
    pebble::BumpAllocator::ScopedAllocation alloc_guard{
        alloc.set_allocation_scope()};
    [[maybe_unused]] auto _2{
        alloc.raw_alloc(100)};  // advance buffer pos after alloc guard
    [[maybe_unused]] auto _3{
        alloc.raw_alloc(100)};  // advance buffer pos after alloc guard
  }
  EXPECT_EQ(pos,
            alloc.get_buffer_offset());  // buffer pos should have been reset
                                         // to last pos befor alloc guard
}

TEST(pebble_BumpAllocator, expect_multi_scoped_allocation_reset) {
  pebble::BumpAllocator alloc{1024};
  {
    auto outer_scope_guard{alloc.set_allocation_scope()};
    std::size_t pos{0};
    {
      [[maybe_unused]] auto _1{
          alloc.raw_alloc(10)};         // advance buffer pos before alloc guard
      pos = alloc.get_buffer_offset();  // get buffer pos
      pebble::BumpAllocator::ScopedAllocation alloc_guard{
          alloc.set_allocation_scope()};
      [[maybe_unused]] auto _2{
          alloc.raw_alloc(100)};  // advance buffer pos after alloc guard
      [[maybe_unused]] auto _3{
          alloc.raw_alloc(100)};  // advance buffer pos after alloc guard
      std::size_t pos_inner{alloc.get_buffer_offset()};
      auto lambda = [pos_inner, &alloc]() {
        auto scope_guard{alloc.set_allocation_scope()};
        [[maybe_unused]] auto _4{alloc.raw_alloc(30)};
        EXPECT_NE(pos_inner, alloc.get_buffer_offset());
      };
      lambda();
      EXPECT_EQ(
          pos_inner,
          alloc.get_buffer_offset());  // buffer pos should have been reset
                                       // to the inner pos due to alloc guard
                                       // at the beginning of the lambda
    }
    EXPECT_EQ(pos,
              alloc.get_buffer_offset());  // buffer pos should have been reset
                                           // to last pos before alloc guard
  }
  EXPECT_EQ(alloc.get_buffer_offset(), 0);
}

// TEST(pebble_BumpAllocator, expect_static_assert_false_for_array_alloc) {
//   pebble::BumpAllocator alloc{1024};
//   auto _{alloc.alloc<int[3]>()}; // fails to compile
// }
