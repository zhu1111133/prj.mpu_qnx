#include "MockIKeyManagerConfig.hpp"
#include "config/IKeyManagerConfig.hpp"
#include "config/seccfg/Factory.hpp"
#include <algorithm>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
svc::crypto::config::IKeyManagerConfig& GetInstance(const std::string& rootPath)
{
    static svc::crypto::config::test::MockIKeyManagerConfig cfgMgr;
    return cfgMgr;
}
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
