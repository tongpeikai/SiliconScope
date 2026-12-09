#include "siliconscope.hpp"
#include <filesystem>
#include <fstream>
#include <string>
namespace ss { static double num(std::string s){try{return std::stod(s);}catch(...){return 0;}} std::vector<ThermalSample> read_thermal(const std::string& root){std::vector<ThermalSample>r;auto base=std::filesystem::path(root)/"class/thermal";if(!std::filesystem::exists(base))return r;for(auto&e:std::filesystem::directory_iterator(base)){std::ifstream f(e.path()/"temp");std::string s;if(f>>s)r.push_back({e.path().filename().string(),num(s)/1000,0,0});}return r;}}
