#include "pebble/allocators/free_list_allocator.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <new>

#include "pebble/allocators/allocator_concept.hpp"
#include "pebble/allocators/common.hpp"

std::size_t pebble::VariableSizeFreeListAllocator::determine_chunk_size(
    const std::byte* ptr, const std::size_t n) {
  const std::byte* const natural_alloc_end{
      internal::align_up(ptr + n, alignof(FreeChunk))};
  const std::byte* const min_alloc_end{
      internal::align_up(ptr + sizeof(FreeChunk), alignof(FreeChunk))};
  return static_cast<std::size_t>(std::max(natural_alloc_end, min_alloc_end) -
                                  ptr);
}

// Q: can we only align_up once and remove the alignup within chunk size?

void* pebble::VariableSizeFreeListAllocator::raw_alloc(
    const std::size_t n, const std::size_t alignment) {
  if (n == 0) return m_buffer_pos;
  // check if there is a suitable free chunk
  FreeChunk* prev_chunk{nullptr};
  for (FreeChunk* current_chunk{m_free_list_start}; current_chunk != nullptr;
       prev_chunk = current_chunk, current_chunk = current_chunk->next_chunk) {
    const auto chunk_ptr{reinterpret_cast<const std::byte*>(current_chunk)};
    // need to be aligned with the wanted alignment. It is at least algined to
    // the FreeChunk header alignment
    std::byte* const alloc_pos{internal::align_up(chunk_ptr, alignment)};
    const std::size_t alloc_size{determine_chunk_size(alloc_pos, n)};
    // check if the proposed alloc block [alloc_pos, alloc_pos + alloc_size)
    // leaves suitable FreeChunk blocks (before alloc_pos and after alloc_pos +
    // alloc_size) when taking the memory alloc block out of the current chunk
    if (((chunk_ptr == alloc_pos) ||
         (chunk_ptr + sizeof(FreeChunk) <= alloc_pos)) &&
        ((alloc_pos + alloc_size == chunk_ptr + current_chunk->size) ||
         ((alloc_pos + alloc_size + sizeof(FreeChunk)) <=
          (chunk_ptr + current_chunk->size)))) {
      bool has_before_block{alloc_pos != chunk_ptr};
      bool has_after_block{(chunk_ptr + current_chunk->size) !=
                           (alloc_pos + alloc_size)};
      bool current_chunk_is_list_start{prev_chunk == nullptr};
      if (has_before_block) {
        // the after block - place at the free list start
        if (has_after_block) {
          auto new_chunk{reinterpret_cast<FreeChunk*>(alloc_pos + alloc_size)};
          new_chunk->size = static_cast<std::size_t>(
              (chunk_ptr + current_chunk->size) - alloc_pos);
          new_chunk->next_chunk = m_free_list_start;
          m_free_list_start = new_chunk;
        }
        // the before block is the current chunk with reduced size
        current_chunk->size = static_cast<std::size_t>(alloc_pos - chunk_ptr);
      }  // the after block without before block - replace the current chunk
      else if (has_after_block) {
        auto new_chunk{reinterpret_cast<FreeChunk*>(alloc_pos + alloc_size)};
        new_chunk->size = static_cast<std::size_t>(
            (chunk_ptr + current_chunk->size) - alloc_pos);
        new_chunk->next_chunk = current_chunk->next_chunk;
        if (current_chunk_is_list_start) {
          m_free_list_start = new_chunk;
        } else {
          prev_chunk->next_chunk = new_chunk;
        }
      }  // no before and after blocks - complete chunk replaced
      else {
        if (current_chunk_is_list_start)
          m_free_list_start = current_chunk->next_chunk;
        else
          prev_chunk->next_chunk = current_chunk->next_chunk;
      }
      return alloc_pos;
    }
  }
  // else try to allocate new
  std::byte* alloc_pos{m_buffer_pos};
  if (!(reinterpret_cast<std::uintptr_t>(m_buffer_pos) % alignment)) {
    // if current pos is already properly aligned
    m_buffer_pos += determine_chunk_size(m_buffer_pos, n);
  } else {
    // else align properly but leave enough space for free chunk
    alloc_pos = internal::align_up(m_buffer_pos + sizeof(FreeChunk), alignment);
    // we need to advance and put a new free chunk into the list
    auto new_chunk{reinterpret_cast<FreeChunk*>(m_buffer_pos)};
    new_chunk->next_chunk = m_free_list_start;
    new_chunk->size = static_cast<std::size_t>(alloc_pos - m_buffer_pos);
    m_free_list_start = new_chunk;
    m_buffer_pos = alloc_pos + determine_chunk_size(alloc_pos, n);
  }
  if (m_buffer_pos > (&(*m_buffer) + m_buffer_size)) throw std::bad_alloc{};
  return alloc_pos;
}

void pebble::VariableSizeFreeListAllocator::raw_dealloc(void* const ptr,
                                                        const std::size_t n) {
  if (n == 0) return;
  auto dealloc_front{static_cast<std::byte*>(ptr)};
  std::size_t chunk_size{determine_chunk_size(static_cast<std::byte*>(ptr), n)};
  // merge with existing free chunks
  FreeChunk* prev_chunk{nullptr};
  for (FreeChunk* current_chunk{m_free_list_start}; current_chunk != nullptr;
       current_chunk = current_chunk->next_chunk) {
    if (dealloc_front ==
        (reinterpret_cast<std::byte*>(current_chunk) + current_chunk->size)) {
      dealloc_front = reinterpret_cast<std::byte*>(current_chunk);
      chunk_size += current_chunk->size;
      if (prev_chunk != nullptr) {
        prev_chunk->next_chunk = current_chunk->next_chunk;
      } else {
        m_free_list_start = current_chunk->next_chunk;
      }
    } else if ((dealloc_front + chunk_size) ==
               reinterpret_cast<std::byte*>(current_chunk)) {
      chunk_size += current_chunk->size;
      if (prev_chunk != nullptr) {
        prev_chunk->next_chunk = current_chunk->next_chunk;
      } else {
        m_free_list_start = current_chunk->next_chunk;
      }
    } else {
      prev_chunk = current_chunk;
    }
  }
  if ((dealloc_front + chunk_size) == m_buffer_pos) {
    // if the deallocated chunk touches the unallocated area
    m_buffer_pos = dealloc_front;
  } else {
    // else insert as new free chunk
    auto free_chunk{reinterpret_cast<FreeChunk* const>(dealloc_front)};
    free_chunk->size = chunk_size;
    free_chunk->next_chunk = m_free_list_start;
    m_free_list_start = free_chunk;
  }
}

std::size_t pebble::VariableSizeFreeListAllocator::get_buffer_offset() const {
  return static_cast<std::size_t>(m_buffer_pos - &(*m_buffer));
}

std::size_t pebble::VariableSizeFreeListAllocator::get_free_list_len() const {
  std::size_t chunk_counter{0};
  for (FreeChunk* free_chunk{m_free_list_start}; free_chunk != nullptr;
       free_chunk = free_chunk->next_chunk) {
    ++chunk_counter;
  }
  return chunk_counter;
}

static_assert(pebble::Allocator<pebble::VariableSizeFreeListAllocator>);
