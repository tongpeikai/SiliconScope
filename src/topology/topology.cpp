#include "siliconscope.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
namespace fs=std::filesystem; namespace ss {
static std::string read(const fs::path&p){std::ifstream f(p);std::string s;std::getline(f,s);return s;}
static int integer(const fs::path&p,int fallback=-1){auto s=read(p);try{return s.empty()?fallback:std::stoi(s);}catch(...){return fallback;}}
Topology discover_topology(const std::string& root){Topology t;fs::path base=fs::path(root)/"devices/system/cpu";if(!fs::exists(base))return t;for(auto&e:fs::directory_iterator(base)){auto n=e.path().filename().string();if(n.rfind("cpu",0)!=0||n.size()==3)continue;int id=integer(e.path()/"uevent");try{id=std::stoi(n.substr(3));}catch(...){continue;}CpuInfo c;c.cpu=id;c.online=read(e.path()/"online")!="0";if(id==0)c.online=true;c.package=integer(e.path()/"topology/physical_package_id");c.core=integer(e.path()/"topology/core_id");auto nd=fs::path(root)/"devices/system/node";if(fs::exists(nd))for(auto&x:fs::directory_iterator(nd)){auto list=read(x.path()/"cpulist");if(list.find(std::to_string(id))!=std::string::npos)c.numa=integer(x.path()/"numa_node",integer(x.path()/"node_id"));}auto cache=e.path()/"cache";if(fs::exists(cache))for(auto&x:fs::directory_iterator(cache)){auto ty=read(x.path()/"type");if(!ty.empty())c.cache[ty+"_size"]=read(x.path()/"size");}t.cpus.push_back(c);}return t;}
std::string Topology::to_json()const{std::ostringstream o;o<<"{\"cpus\":[";for(size_t i=0;i<cpus.size();++i){auto&c=cpus[i];if(i)o<<",";o<<"{\"cpu\":"<<c.cpu<<",\"package\":"<<c.package<<",\"core\":"<<c.core<<",\"numa\":"<<c.numa<<",\"online\":"<<(c.online?"true":"false")<<",\"cache\":{";size_t j=0;for(auto&[k,v]:c.cache){if(j++)o<<",";o<<"\""<<k<<"\":\""<<v<<"\"";}o<<"}}";}o<<"]}";return o.str();}
}
