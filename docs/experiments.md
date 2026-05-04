# Experiments

This document serves as projects notes throughout development.

## Hand-crafted experiments

No idea yet.

## Structured tests
State the invariants of the allocator and test their validity through property testing.
Utilize fuzzy testing to discover the workload data space, localize interesting workload distributions, and add these to the benchmark workload arsenal.

The technology stack for benchmarking will are supported by two packages:
- https://github.com/google/benchmark
- https://github.com/google/fuzztest
