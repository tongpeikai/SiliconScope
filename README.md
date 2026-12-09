# SiliconScope

Linux CPU architecture and hardware performance intelligence platform. The current MVP implements sysfs CPU/cache/NUMA topology discovery, a real `perf_event_open` PMU sampler with explicit permission fallback, memory access benchmarks, thermal-zone collection, and scheduler context-switch metrics.

## Build
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build -j4
ctest --test-dir build --output-on-failure
./build/siliconscope
```

WSL2 may expose limited thermal and PMU interfaces; output reports unavailable features instead of fabricating values.

## Architecture

```text
Linux sysfs/procfs/perf_event_open
              |
      siliconscope_core (C++20)
   /topology /pmu /memory /thermal /scheduler
              |
      CLI + CSV reports + osquery SDK extension boundary
```

The original implementation is SiliconScope-owned under `src/`, `include/`, and `tests/`. The osquery checkout remains an upstream dependency; no upstream code is copied into this repository.
