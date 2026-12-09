// SiliconScope-owned osquery extension boundary.
// Compile with the osquery SDK: -DOSQUERY_EXTENSION_SDK and the SDK include/lib paths.
#ifdef OSQUERY_EXTENSION_SDK
#include <osquery/sdk/sdk.h>
#include "siliconscope.hpp"
class CpuArchitectureTable final : public osquery::TablePlugin { public: osquery::TableColumns columns() const override { return {{"cpu",osquery::ColumnType::INTEGER},{"package",osquery::ColumnType::INTEGER},{"core",osquery::ColumnType::INTEGER},{"numa",osquery::ColumnType::INTEGER},{"online",osquery::ColumnType::INTEGER}}; } osquery::QueryData generate(osquery::QueryContext&) override { osquery::QueryData out; for(auto& c:ss::discover_topology().cpus) out.push_back({{"cpu",std::to_string(c.cpu)},{"package",std::to_string(c.package)},{"core",std::to_string(c.core)},{"numa",std::to_string(c.numa)},{"online",c.online?"1":"0"}}); return out; }};
int main(int argc,char**argv){ osquery::Initializer init(argc,argv); osquery::registerExtension("siliconscope", "SiliconScope Linux hardware intelligence", {std::make_shared<CpuArchitectureTable>()}); return osquery::startExtension("siliconscope", "SiliconScope", "siliconscope.sock"); }
#else
int main(){return 2;}
#endif
