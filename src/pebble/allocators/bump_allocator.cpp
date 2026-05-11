#include "pebble/allocators/bump_allocator.hpp"

#include <cstddef>
#include <new>

#include "pebble/allocators/allocator_concept.hpp"
#include "pebble/allocators/common.hpp"

void* pebble::BumpAllocator::raw_alloc(const std::size_t n,
                                       const std::size_t alignment) {
  m_buffer_pos = internal::align_up(m_buffer_pos, alignment) + n;
  if (get_buffer_offset() > m_buffer_size) throw std::bad_alloc();
  return m_buffer_pos - n;
}

std::size_t pebble::BumpAllocator::get_buffer_offset() const {
  return static_cast<std::size_t>(m_buffer_pos - &(*m_buffer));
}

static_assert(pebble::Allocator<pebble::BumpAllocator>);
