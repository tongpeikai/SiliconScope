#include "siliconscope.hpp"
#include <cassert>
int main(){auto t=ss::discover_topology();assert(!t.cpus.empty());assert(ss::discover_topology("/missing").cpus.empty());return 0;}
