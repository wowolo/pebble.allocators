# Journey - personal notes along the way

I want to take some notes as I progress within the project.
As disclaimer, this is not at all relevant for technical details and can be ignored without missing out on technical details.
Don't be a submarine - I have read once that a common approach any kind of project is to first dive into the underlying principles of whatever problems that the project tries to tackle.
This project should not be that way.
A more brave approach where thoughts are examined early and critically evaluated leads to more genuine insights and creative interactions with the problem - I think.
To help the project and myself to stay true to this goal, this document tracks progress in this project on a more personal note and provides a few reflections as we go.

## 1) Implement something - the bump allocator

In the spirit of the initial paragraph, let's just implement something naively first (and hopefully learn through our errors).
The first allocator implementation will be the bump allocator.

## 2) Implement more - the variable size free list allocator

We have implemented a minimal functional bump allocator with a minimal test suite supported by the GTest library.
Its implementation brought alignment into focus.
Next, we will look into the implementation of allocators using free lists which tracks any deallocated memory for re-use.
A quite interesting feature is the fact that its linked list data structure is utilizing the freed memory that it is tracking.
The implementation of the variable size allocator required a few considerations regarding the "arithmetic of memory allocation" since each chunk has to be large enough to contain a node within the free list and also satisfy the alignment properties.

## [[maybe]] 3) Start experimenting

We have highlighted two pillars for the development of the allocators.
One is testing and the other one are experiments.
Throughout the development we have utilized unit tests to cover checks of core functionalities and edge cases as soon as it was feasible.
Now it is time to dedicate effort to the experiments part to establish early in the project that this is a true pillar and not just an item in the README file.

## [[maybe]] 4) Learn (a bit) from the pros - looking into the jemalloc implementation
