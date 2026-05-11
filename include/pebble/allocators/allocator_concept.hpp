#pragma once

#include <concepts>
#include <cstddef>

// #include "pebble/allocators/bump_allocator.hpp"

namespace pebble {
namespace internal {
struct ProbeType {};
}  // namespace internal

template <typename A>
concept Allocator = requires(
    A a, const std::size_t n, const std::size_t alignment, void* const raw_ptr,
    internal::ProbeType* const ptr, internal::ProbeType) {
  { a.raw_alloc(n, alignment) } -> std::same_as<void*>;
  { a.raw_dealloc(raw_ptr, n) } -> std::same_as<void>;
  {  // default alloc call for one element of ProbeType
    a.template alloc<internal::ProbeType>()
  } -> std::same_as<internal::ProbeType*>;
  { a.template dealloc<internal::ProbeType>(ptr, n) } -> std::same_as<void>;
  {
    a.template alloc<internal::ProbeType>(n)
  } -> std::same_as<internal::ProbeType*>;
  { a.get_buffer_start() } -> std::same_as<const std::byte*>;
  { a.get_buffer_size() } -> std::same_as<std::size_t>;
  { a.get_buffer_offset() } -> std::same_as<std::size_t>;
};
// static_assert(pebble::internal::Allocator<pebble::BumpAllocator>);
}  // namespace pebble
