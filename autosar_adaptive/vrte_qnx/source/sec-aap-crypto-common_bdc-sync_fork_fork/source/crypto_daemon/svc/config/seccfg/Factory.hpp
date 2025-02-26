/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FACTORY_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FACTORY_HPP

#include "config/IKeyManagerConfig.hpp"
#include "ksp/deployment/IPersistantKeyManager.hpp"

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
/// @brief Get a key management configuration instance
/// @param[in] rootPath
/// @returns key manager configuration instance
svc::crypto::config::IKeyManagerConfig& GetKeyManagerConfigInstance(const std::string& rootPath);

/// @brief Get a persistant key management instance
/// @returns a shared pointer to persistant key manager
svc::crypto::ksp::deployment::IPersistantKeyManager::Sptr GetPersistantKeyManagerInstance();

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
