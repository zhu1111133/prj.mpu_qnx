/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CRYPTO_PROVIDER_CONFIG_PARSER_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_CRYPTO_PROVIDER_CONFIG_PARSER_HPP

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "config/IKeyManagerConfig.hpp"
#include "config/seccfg/fs/Dir.hpp"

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

/// Class for Crypto Provider Configuration Parser
class CryptoProviderConfigParser final
{
public:
    /// Constructor
    /// @param[in] dir file system directory object
    /// @param[in] rootPath
    CryptoProviderConfigParser(fs::Dir& dir, core::StringView rootPath);

    /// parse crypto provider mappings
    /// @returns  Map of instance specifier string to crypto provider name
    core::Result<svc::crypto::config::CryptoProviderConfigMapping> Parse();

private:
    /// fs dir
    fs::Dir& mDir;

    /// Root path
    core::String mRootPath;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
