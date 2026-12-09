#include "siliconscope.hpp"
#include <cassert>
int main(){ss::PmuMetrics p;p.instructions=100;p.cycles=50;p.cache_refs=100;p.cache_misses=5;assert(p.ipc()==2);assert(p.miss_rate()==.05);return 0;}
