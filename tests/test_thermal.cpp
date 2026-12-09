#include "siliconscope.hpp"
#include <cassert>
int main(){auto t=ss::read_thermal("/missing");assert(t.empty());return 0;}
