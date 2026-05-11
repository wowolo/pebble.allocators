# Bump allocator

This is the first allocator that has been implemented within the `pebble.allocators` project.
A quite pressing consideration at the start of the implementation was the topic of data alignment.
Instead of trying to fully explain our alignment considerations here, we will refer to the resources that have helped us to guide our initial implementation:
- https://stackoverflow.com/questions/61647725/custom-allocator-and-memory-alignment - great pointers to understand the impact of memory alignment
- https://os.phil-opp.com/allocator-designs/ - explains the bit computation behind `align_up` and contains an allocator overview (bump, linked list, fixed size block)
- https://en.wikipedia.org/wiki/False_sharing - insightful consequence on multicore data access of the same cache line

To summarize, we are supporting type based alignment where we derive the alignment from the given type, as well as manually passed alignment.
Consequently, we have the following methods in our `BumpAllocator`:
```
class BumpAllocator {
  ...
public:
  // type based alignment
  template <typename T>
  T* alloc(std::size_t n = 1);

  // manually passed alignment
  void* raw_alloc(std::size_t n,
                  std::size_t alignment = alignof(std::max_align_t));
  ...
};
```
Note that we default to `std::max_align_t` which provides a type with maximal alignment among all fundamental C++ types which allows for an implementation with safe alignment at the cost of potentially higher memory consumption.

The bump allocator implementation also supports scoped allocations that are automatically deallocated upon leaving the current scope.
Namely, the method
```
BumpAllocator::set_allocation_scope
```
returns a `BumpAllocator::ScopedAllocation` object that records the current position of the bump allocator and resets the bump allocator's position to this upon its destruction.
Importantly, any allocation before the creation of the `BumpAllocator::ScopedAllocation` will not be deallocated upon its destruction.
Effectively, we can implement stack like allocation patterns.
