#include "config/seccfg/CryptoProviderConfigParser.hpp"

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

CryptoProviderConfigParser::CryptoProviderConfigParser(const FsUtil& fs): mFs{fs}
{
}

core::Result<svc::crypto::config::CryptoProviderConfigMapping>
CryptoProviderConfigParser::Parse(const std::string& rootPath) const
{
    return {{}};
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
