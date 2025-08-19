#include "MockIKeyManagerConfig.hpp"
#include "MockIPersistantKeyManager.hpp"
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
svc::crypto::config::IKeyManagerConfig& GetKeyManagerConfigInstance(const std::string& rootPath)
{
    static svc::crypto::config::test::MockIKeyManagerConfig cfgMgr;
    return cfgMgr;
}

std::shared_ptr<svc::crypto::ksp::deployment::IPersistantKeyManager> GetPersistantKeyManagerInstance()
{
    std::shared_ptr<svc::crypto::ksp::deployment::test::MockIPersistantKeyManager>
        mockPersistantKeyManager(new svc::crypto::ksp::deployment::test::MockIPersistantKeyManager);
    return mockPersistantKeyManager;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
