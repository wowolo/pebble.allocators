# Pool allocator

After the bump allocator, we explore different variations of the pool allocator.

Free list implementation with variable size memory.
// Should we implement a minimal usage ratio for chunks?
// Should we implement merging of neighboring chunks if free? (by keeping addresses sorted?)
// Red black tree data structure instead of linked list implementation

Free list implementation with fixed size memory.

Pool allocator based on free lists.

General purpose allocator with multiple fixed size allocators.

Note that the concepts above are orthogonal to each other and can be configured independently in our final pool allocator.

- https://os.phil-opp.com/allocator-designs - free list intro, merging of free chunks
- https://github.com/mtrebi/memory-allocators - fixed size free lists and ideas different free list data structure
- https://8dcc.github.io/programming/pool-allocator.html - C implementation
