#include "siliconscope.hpp"
#include <cassert>
int main(){auto b=ss::run_benchmarks();assert(b.size()>=6);for(auto&x:b)assert(x.bytes>0&&x.seconds>0);return 0;}
