#include "siliconscope.hpp"
#include <fstream>
#include <string>
namespace ss { SchedulerMetrics read_scheduler(){SchedulerMetrics m;std::ifstream f("/proc/self/status");std::string k,v;while(f>>k>>v){if(k=="voluntary_ctxt_switches:")m.voluntary=std::stoull(v);if(k=="nonvoluntary_ctxt_switches:")m.involuntary=std::stoull(v);}m.available=true;return m;}}
