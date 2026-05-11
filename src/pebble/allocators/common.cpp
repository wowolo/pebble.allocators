#include "pebble/allocators/common.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>

std::byte* pebble::internal::align_up(const std::byte* const start_ptr,
                                      const std::uintptr_t alignment) {
  assert(alignment % 2 == 0 && "expect alignment to be a power of two");
  std::uintptr_t start_addr{reinterpret_cast<std::uintptr_t>(start_ptr)};
  return reinterpret_cast<std::byte*>((start_addr + alignment - 1) &
                                      ~(alignment - 1));
}
