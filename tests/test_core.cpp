#include "siliconscope.hpp"
#include <cassert>
int main(){auto t=ss::discover_topology();assert(!t.cpus.empty());assert(ss::discover_topology("/definitely/missing").cpus.empty());auto b=ss::run_benchmarks();assert(b.size()>=6);for(auto&x:b)assert(x.seconds>0&&x.bandwidth_gbps>0);auto s=ss::read_scheduler();assert(s.available);auto p=ss::profile_self(.01);assert(p.ipc()>=0&&p.miss_rate()>=0);return 0;}
