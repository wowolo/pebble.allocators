# Allocators - some implementations

This repo goes through a few implementations of memory allocators.
The idea is to iteratively improve the implementations through third party resources (books, blog posts, papers) and through benchmarking the implementations.

## Repository structure

The directory `src/` contains the different allocator implementations:
- `src/pebble.bump_allocator/` - implement a bump allocator
- `src/pebble.free_list_allocator/` - implement a free list allocator
- `src/pebble.pool_allocator/` - implement a pool allocator
- `src/pebble.segregated_free_list_allocator/` - implement a segregated free list allocator (like jemalloc / tcmalloc)
- `src/pebble.thread_local_allocator/` - implement a thread local allocator

Future projects could be slab allocator, arena allocator, lock free lists, numa aware allocation, cache-line alignment strategies, or mmap-based allocator.

The `benchmarks/` directory contains the code for benchmarking and the results of each experiment.
The experiments are a mix of hand-crafted benchmark setups and fuzzy/property testing derived setups.
Throughout the development phase of this project we will add more details regarding the project's approach to benchmarking.

## Testing

In order to validate our code we write tests for correctness checks.
Our test suites consist of unit tests that are created by hand.
These should cover core functionalities and common edge cases.
The second type of tests that we deploy are property tests driven by fuzzy input data discovery.
Property tests allow us to state invariants for our allocators while fuzzy inputs are the result of exploring the program's input space on the search for problematic inputs.

## Experiments

Another core validation criteria are experiments where we monitor the performance behavior of our code for different workloads.
Similar to our testing strategy, our experiments can be structured into two categories.
Hand-crafted experiments that mimic common workloads, and exploratory workloads, i.e., workloads which have been discovered through a fuzzy input discovery approach.
More details can be found in `docs/experiments.md`.

## Resources

### Repositories

- https://github.com/jemalloc/jemalloc
- https://github.com/google/tcmalloc
- https://github.com/chintan-27/BumpAllocator

### Blog posts

- https://www.meetingcpp.com/blog/items/Increasing-Security--Fuzz-Testing-Cpp.html
- https://www.modernescpp.com/index.php/memory-pool-allocators-with-jonathan-mueller/
- https://dmitrysoshnikov.com/compilers/writing-a-pool-allocator/
- https://www.dgtlgrove.com/p/untangling-lifetimes-the-arena-allocator
- https://screwjankgames.github.io/engine%20programming/2020/09/24/writing-your-own-memory-allocators.html

### Papers

- [Reconsidering Custom Memory Allocation; Zorn, McKinley][https://dl.acm.org/doi/epdf/10.1145/582419.582421]
- [GreenMalloc][https://arxiv.org/pdf/2510.21405]
- [SpeedMalloc][https://arxiv.org/pdf/2508.20253]
- [Metall: Persistent Memory Allocator for Data-Centric Analytics][https://arxiv.org/pdf/2108.07223v2]
