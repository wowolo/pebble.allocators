#pragma once

#include <cassert>
#include <cstddef>
#include <memory>
#include <type_traits>

namespace pebble {

class BumpAllocator {
 public:
  BumpAllocator(const std::size_t buffer_size)
      : m_buffer{new std::byte[buffer_size]},
        m_buffer_size{buffer_size},
        m_buffer_pos{&(*m_buffer)}  // initialization order well-defined since
                                    // C++17 -> m_buffer before m_buffer_pos
  {}

  // no copying - TODO change that?
  BumpAllocator(const BumpAllocator&) = delete;
  BumpAllocator& operator=(const BumpAllocator&) = delete;
  // no moving - TODO change that
  BumpAllocator(BumpAllocator&&) = delete;
  BumpAllocator& operator=(BumpAllocator&&) = delete;

  // Allocating n=0 bytes moves the internal memory position pointer to the next
  // buffer position that satisfies the alignment requirement and returns the
  // resulting address.
  [[nodiscard]] void* raw_alloc(
      const std::size_t n,
      const std::size_t alignment = alignof(std::max_align_t));
  void raw_dealloc(void* const, const std::size_t) {}

  template <typename T>
    requires(!std::is_array_v<T>)
  [[nodiscard]] T* alloc(std::size_t n = 1);
  template <typename T>
  void dealloc(T* const, const std::size_t) {}

  class ScopedAllocation {
   public:
    ScopedAllocation(std::byte* const reset, std::byte*& buffer_pos_ref)
        : m_reset{reset}, m_buffer_pos_ref{buffer_pos_ref} {}

    ~ScopedAllocation() { m_buffer_pos_ref = m_reset; }

   private:
    std::byte* const m_reset;
    std::byte*& m_buffer_pos_ref;  // reference to the buffer position pointer
  };

  // All consecutive allocations within this scope will be freed once the scoped
  // allocation return value goes out of scope. This does not apply to previous
  // allocations within the same scope.
  ScopedAllocation set_allocation_scope() {
    return ScopedAllocation(m_buffer_pos, m_buffer_pos);
  }

  const std::byte* get_buffer_start() const { return &(*m_buffer); }
  std::size_t get_buffer_size() const { return m_buffer_size; }
  std::size_t get_buffer_offset() const;

 private:
  const std::unique_ptr<std::byte> m_buffer;
  std::size_t m_buffer_size;
  std::byte* m_buffer_pos;
};
}  // namespace pebble

template <typename T>
  requires(!std::is_array_v<T>)
T* pebble::BumpAllocator::alloc(std::size_t n) {
  if constexpr (std::is_array_v<T>)
    static_assert(false, "array expressions are not supported");
  return static_cast<T*>(raw_alloc(sizeof(T) * n, alignof(T)));
}
