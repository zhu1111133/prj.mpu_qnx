#include "CryptoProviderConfigParser.hpp"

#include "CryptoLog.hpp"
#include "config/seccfg/FsImpl.hpp"
#include "seccfg_config_schema_generated.h"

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

namespace
{

const char* kConfigPath = "crypto_provider/crypto_provider_mappings.bin";

}

CryptoProviderConfigParser::CryptoProviderConfigParser(const FsUtil& fs): mFs{fs}
{
}

core::Result<svc::crypto::config::CryptoProviderConfigMapping>
CryptoProviderConfigParser::Parse(const std::string& rootPath) const
{
    const auto file = rootPath + kConfigPath;

    CLOG_INFO("Read file location = %s", file.c_str());

    std::vector<std::uint8_t> buf;
    if (!mFs.ReadFile(file, buf))
    {
        // TODO: return error if we don't have the right config
        CLOG_ERROR("failed to read config file");
        return {{}};
    }

    CryptoProviderMappingsT mappings;
    flatbuffers::GetRoot<CryptoProviderMappings>(buf.data())->UnPackTo(&mappings);

    svc::crypto::config::CryptoProviderConfigMapping result;

    for (const auto& val: mappings.crypto_provider_mappings)
    {
        static_cast<void>(result.emplace(core::String{val->instance_specifier},
                                         core::String{val->crypto_provider_name}));
    }

    return result;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
