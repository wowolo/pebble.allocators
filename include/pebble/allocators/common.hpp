#pragma once

#include <cstddef>
#include <cstdint>

namespace pebble::internal {
// Increase the buffer position to meet the given alignment requirement.
// Requires alignment to be a power of two.
std::byte* align_up(const std::byte* const start_ptr,
                    const std::uintptr_t alignment);
}  // namespace pebble::internal
