#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>

#include "pebble/allocators/common.hpp"

namespace pebble {
class VariableSizeFreeListAllocator {
 public:
  VariableSizeFreeListAllocator(const std::size_t buffer_size)
      : m_buffer{new std::byte[buffer_size]},
        m_buffer_size{buffer_size},
        // guarantee FreeChunk alignment
        m_buffer_pos{internal::align_up(&(*m_buffer), alignof(FreeChunk))} {
    if (m_buffer_pos != &(*m_buffer))
      throw std::runtime_error{"buffer not FreeChunk aligned"};
  }

  [[nodiscard]] void* raw_alloc(
      const std::size_t n,
      const std::size_t alignment = alignof(std::max_align_t));
  void raw_dealloc(void* const ptr, std::size_t n);

  template <typename T>
    requires(!std::is_array_v<T>)
  [[nodiscard]] T* alloc(const std::size_t n = 1);
  template <typename T>
  void dealloc(T* const ptr, const std::size_t n = 1);

  const std::byte* get_buffer_start() const { return &(*m_buffer); }
  std::size_t get_buffer_size() const { return m_buffer_size; }
  std::size_t get_buffer_offset() const;
  std::size_t get_free_list_len() const;

  struct FreeChunk {
    FreeChunk* next_chunk;
    std::size_t size;
  };

 private:
  const std::unique_ptr<std::byte> m_buffer;
  std::size_t m_buffer_size;
  std::byte* m_buffer_pos;
  FreeChunk* m_free_list_start{nullptr};

  // helper to determine the actual allocation size based on the start pointer
  // and the size requirement n.
  // The ptr is assumed to be aligned by alignof(FreeChunk).
  std::size_t determine_chunk_size(const std::byte* ptr, const std::size_t n);
};

template <typename T>
  requires(!std::is_array_v<T>)
T* pebble::VariableSizeFreeListAllocator::alloc(std::size_t n) {
  return static_cast<T*>(raw_alloc(sizeof(T) * n, alignof(T)));
}

template <typename T>
void pebble::VariableSizeFreeListAllocator::dealloc(T* const ptr,
                                                    std::size_t n) {
  raw_dealloc(ptr, sizeof(T) * n);
}

class FixedSizeAllocator {
 private:
  struct FreeNode {
    std::byte* next_chunk;
  };
  struct FreeList {};
};
}  // namespace pebble
