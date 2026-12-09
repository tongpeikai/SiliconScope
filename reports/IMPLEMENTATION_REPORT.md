# Implementation Report

Original work is in `src/`, `include/`, and `tests/`: sysfs topology/cache/NUMA parsing, PMU counters, memory benchmark, thermal collector, scheduler collector, and analysis output. `osquery_extension/` provides the SDK integration boundary and custom table registration pattern.

## Phase 2
- PMU output now includes IPC, cache miss rate, branch miss rate, and explicit errno degradation.
- Benchmarks now emit  for sequential/random working sets.
- The extension boundary remains SDK-gated because the 5.24.1 source checkout does not contain a distributable SDK header bundle; integration source is isolated under .
