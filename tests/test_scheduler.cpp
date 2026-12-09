#include "siliconscope.hpp"
#include <cassert>
int main(){auto s=ss::read_scheduler();assert(s.available);return 0;}
