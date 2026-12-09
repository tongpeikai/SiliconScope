# SiliconScope osquery Extension

This directory contains the extension integration boundary. The extension is intentionally separate from the upstream checkout: it links `siliconscope_core` and registers five tables (`cpu_architecture_info`, `cpu_pmu_metrics`, `cpu_memory_benchmark`, `cpu_thermal_diagnostics`, `cpu_scheduler_metrics`) through the official osquery SDK. Build it against an installed osquery SDK or the matching `osquery/osquery` extension headers.

The core library remains independently buildable and testable when the SDK is unavailable.
