#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CRYPTO_PROVIDER_CONFIG_PARSER_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CRYPTO_PROVIDER_CONFIG_PARSER_HPP

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "config/IKeyManagerConfig.hpp"
#include "config/seccfg/FsUtil.hpp"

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

class CryptoProviderConfigParser
{
public:
    CryptoProviderConfigParser(const FsUtil& fs);

    core::Result<svc::crypto::config::CryptoProviderConfigMapping>
    Parse(const std::string& rootPath) const;

private:
    const FsUtil& mFs;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
