#include "siliconscope.hpp"
#include <cassert>
int main(){auto p=ss::profile_self(.005);assert(p.ipc()>=0);assert(p.miss_rate()>=0);return 0;}
