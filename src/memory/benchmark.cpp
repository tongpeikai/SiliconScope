#include "siliconscope.hpp"
#include <vector>
#include <chrono>
#include <random>
namespace ss { std::vector<BenchmarkResult> run_benchmarks(){std::vector<BenchmarkResult> r;for(size_t n:{1<<20,8<<20,64<<20}){std::vector<uint64_t>a(n/8);auto s=std::chrono::steady_clock::now();for(size_t i=0;i<a.size();i+=8)a[i]++;double t=std::chrono::duration<double>(std::chrono::steady_clock::now()-s).count();r.push_back({"sequential",n,1,t,n/t/1e9,t*1e9/(n/8)});std::mt19937 g(1);s=std::chrono::steady_clock::now();for(size_t i=0;i<a.size();++i)a[g()%a.size()]++;t=std::chrono::duration<double>(std::chrono::steady_clock::now()-s).count();r.push_back({"random",n,1,t,n/t/1e9,t*1e9/a.size()});}return r;}}
