/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "CryptoProviderConfigParser.hpp"

#include "CryptoLog.hpp"
#include "config/seccfg/fs/Path.hpp"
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

// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kConfigDir{"crypto_provider"};
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
const char* kConfigFile{"crypto_provider_mappings.bin"};

} // namespace

CryptoProviderConfigParser::CryptoProviderConfigParser(fs::Dir& dir, core::StringView rootPath):
    mDir{dir},
    mRootPath{fs::path::Join(rootPath, kConfigDir)}
{
}

// coverity[autosar_cpp14_m3_4_1_violation] CryptoProviderConfigParser is used in many places
core::Result<svc::crypto::config::CryptoProviderConfigMapping> CryptoProviderConfigParser::Parse()
{
    LOG_INFO << "Read dir:" << mRootPath;

    if (!mDir.Open(mRootPath.c_str()))
    {
        LOG_ERROR << "failed to open config dir";
        return core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
            CryptoErrc::kRuntimeFault);
    }

    std::vector<std::uint8_t> buf{};
    if (!mDir.ReadFile(kConfigFile, buf))
    {
        LOG_ERROR << "failed to read config file";
        return core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
            CryptoErrc::kRuntimeFault);
    }

    flatbuffers::Verifier v{buf.data(), buf.size()};
    if (!v.VerifyBuffer<CryptoProviderMappings>(nullptr))
    {
        LOG_ERROR << "file is corrupted: flatbuffer fails verification";
        return core::Result<svc::crypto::config::CryptoProviderConfigMapping>::FromError(
            CryptoErrc::kRuntimeFault);
    }

    CryptoProviderMappingsT mappings{};
    flatbuffers::GetRoot<CryptoProviderMappings>(buf.data())->UnPackTo(&mappings);

    svc::crypto::config::CryptoProviderConfigMapping result{};

    for (const auto& val: mappings.mappings)
    {
        for (const auto& ispec: val->instance_specifiers)
        {
            static_cast<void>(result.emplace(core::String{ispec}, core::String{val->name}));
        }
    }

    return result;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
