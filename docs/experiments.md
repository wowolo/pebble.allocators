# Experiments

Our experiments should explore the behavior of the allocator implementations under different workloads.
Some of these workloads aim to mimic common workload patterns that occur in a variety of programs while others explore edge cases.
Every experiment should have with a well-defined setup and an initial hypothesis that covers the expected allocator behaviors.
Throughout the experiment we gather data which we hold against our initial hypothesis to further evaluate our hypothesis.

Every experiment is represented by a pure function with the experiment configurations as its input.
An experiment is started with a call to the experiment function.
We strive to parametrize the experiments to change the characteristics of the simulated workloads and re-use them in a more structured benchmark harness.
Moreover, we evaluate allocator invariants within these simulations.
This provides us with experiments where we can benchmark and property test our allocators.

## Configured experiments

The set of configured experiments is based on stored configurations that have been deemed sufficiently relevant to be evaluated within an experiment.
This entails stating hypothesis and their discussion along with relevant documentation.

## Exploring experiments

The set of exploring experiments can be viewed as meta experiments.
We want to explore different simulation workloads by exploring the input space of configurations.
This could allow us to find experiments that challenge either our allocator invariants or their performance (especially performance difference between allocators).
We utilize fuzzy testing to drive the exploration of the configuration space.

## Technology stack

The technology stack for benchmarking is supported by two packages:
- https://github.com/google/benchmark
- https://github.com/google/fuzztest
