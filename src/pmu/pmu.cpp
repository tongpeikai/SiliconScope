#include "siliconscope.hpp"
#include <linux/perf_event.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <chrono>
#include <cstring>
#include <sys/ioctl.h>
namespace ss { static int pe(uint64_t type,uint64_t config){perf_event_attr a{};a.size=sizeof(a);a.type=type;a.config=config;a.disabled=1;a.exclude_kernel=0;a.exclude_hv=1;return syscall(SYS_perf_event_open,&a,0,-1,-1,0);} double PmuMetrics::ipc()const{return cycles?double(instructions)/cycles:0;}double PmuMetrics::miss_rate()const{return cache_refs?double(cache_misses)/cache_refs:0;}
PmuMetrics profile_self(double sec){PmuMetrics m;int f[6]={pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_INSTRUCTIONS),pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_CPU_CYCLES),pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_CACHE_REFERENCES),pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_CACHE_MISSES),pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_BRANCH_INSTRUCTIONS),pe(PERF_TYPE_HARDWARE,PERF_COUNT_HW_BRANCH_MISSES)};for(int x:f)if(x<0){m.error=strerror(errno);for(int y:f)if(y>=0)close(y);return m;}m.supported=true;for(int x:f)ioctl(x,PERF_EVENT_IOC_RESET,0),ioctl(x,PERF_EVENT_IOC_ENABLE,0);auto end=std::chrono::steady_clock::now()+std::chrono::duration<double>(sec);volatile uint64_t z=0;while(std::chrono::steady_clock::now()<end)z+=1;for(int x:f)ioctl(x,PERF_EVENT_IOC_DISABLE,0);uint64_t*v[6];for(int i=0;i<6;i++){v[i]=new uint64_t;read(f[i],v[i],8);close(f[i]);}m.instructions=*v[0];m.cycles=*v[1];m.cache_refs=*v[2];m.cache_misses=*v[3];m.branches=*v[4];m.branch_misses=*v[5];for(auto p:v)delete p;return m;}}
