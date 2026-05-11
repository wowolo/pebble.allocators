# pebble.allocators

This repo goes through various implementations of memory allocators using C++.
The idea is to iteratively improve the implementations through third party resources (books, blog posts, papers) and benchmarking the implementations.

## Repository structure

The directory `src/` contains different allocator implementations:
- `include/pebble/allocators/bump_allocator.hpp` - implement a bump allocator
- `include/pebble/allocators/free_list_allocator.hpp` - implement a free list allocator (for fixed and variable sizes)

Future implementations are planned to be:
- `include/pebble/allocators/pool_allocator.hpp` - implement a pool allocator
- `include/pebble/allocators/segregated_free_list_allocator.hpp` - implement a segregated free list allocator (like jemalloc / tcmalloc)
- `include/pebble/allocators/thread_local_allocator.hpp` - implement a thread local allocator

Future extensions could involve lock free lists, numa aware allocation, cache-line alignment strategies, or mmap-based allocator.

## Testing

Our test suites consist of unit tests that are created by hand which should cover core functionalities and common edge cases.
The second type of tests that we deploy are property tests driven by fuzzy input data discovery.
Property tests allow us to state invariants for our allocators while fuzzy inputs are the result of exploring the program's input space in the search for problematic inputs.

The `tests/` directory contains the code for the unit tests

## Experiments

Another pillar for this project are experiments where we monitor the performance behavior of our code under different workloads.
Similar to our testing strategy, our experiments can be structured into two categories.
Hand-crafted experiments that mimic common workloads, and exploratory workloads, i.e., workloads which have been discovered through a fuzzy input discovery approach.
More details can be found in `docs/experiments.md`.

The `benchmarks/` directory contains the code for the experiments and their benchmark results.

## Resources

### Repositories

- https://github.com/jemalloc/jemalloc
- https://github.com/google/tcmalloc
- https://github.com/chintan-27/BumpAllocator
- https://github.com/foonathan/memory

### Blog posts

- [Allocator (C++)][https://en.wikipedia.org/wiki/Allocator_(C%2B%2B)] - helpful introductory article that outlines the history and role of allocators in C++.
- https://www.modernescpp.com/index.php/memory-pool-allocators-with-jonathan-mueller/ - Jonathan Mueller's allocator implementation
- https://www.foonathan.net/2016/03/boosting-pools-1/ - Jonathan Mueller's allocator implementation and its comparison to `Boost.Pool`
- https://www.meetingcpp.com/blog/items/Increasing-Security--Fuzz-Testing-Cpp.html - comments on fuzzy testing
- https://dmitrysoshnikov.com/compilers/writing-a-pool-allocator/
- https://www.dgtlgrove.com/p/untangling-lifetimes-the-arena-allocator
- https://screwjankgames.github.io/engine%20programming/2020/09/24/writing-your-own-memory-allocators.html

### Papers

- [Reconsidering Custom Memory Allocation; Zorn, McKinley][https://dl.acm.org/doi/epdf/10.1145/582419.582421]
- [GreenMalloc][https://arxiv.org/pdf/2510.21405]
- [SpeedMalloc][https://arxiv.org/pdf/2508.20253]
- [Metall: Persistent Memory Allocator for Data-Centric Analytics][https://arxiv.org/pdf/2108.07223v2]
