#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FACTORY_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FACTORY_HPP

#include "config/IKeyManagerConfig.hpp"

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
svc::crypto::config::IKeyManagerConfig& GetInstance(const std::string& rootPath);

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
