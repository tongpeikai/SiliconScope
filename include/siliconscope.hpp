#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <map>
namespace ss {
struct CpuInfo { int cpu=-1, package=-1, core=-1, numa=-1; bool online=false; std::map<std::string,std::string> cache; };
struct Topology { std::vector<CpuInfo> cpus; std::string to_json() const; };
Topology discover_topology(const std::string& root="/sys");
struct PmuMetrics { bool supported=false; std::string error; uint64_t instructions=0, cycles=0, cache_refs=0, cache_misses=0, branches=0, branch_misses=0; double ipc() const; double miss_rate() const; };
PmuMetrics profile_self(double seconds);
struct BenchmarkResult { std::string mode; size_t bytes=0; int threads=1; double seconds=0, bandwidth_gbps=0, latency_ns=0; };
std::vector<BenchmarkResult> run_benchmarks();
struct ThermalSample { std::string source; double temp_c=0, freq_mhz=0, load=0; };
std::vector<ThermalSample> read_thermal(const std::string& root="/sys");
struct SchedulerMetrics { uint64_t voluntary=0, involuntary=0, migrations=0; bool available=false; std::string error; };
SchedulerMetrics read_scheduler();
}
