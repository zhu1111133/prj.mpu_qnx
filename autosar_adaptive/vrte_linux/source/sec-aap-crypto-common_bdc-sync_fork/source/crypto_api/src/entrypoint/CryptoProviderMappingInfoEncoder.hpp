#ifndef CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERMAPPINGINFOENCODER_HPP
#define CRYPTO_API_SRC_ENTRYPOINT_CRYPTOPROVIDERMAPPINGINFOENCODER_HPP

#include "CryptoLog.hpp"
#include "CryptoProvidersIds.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/string.h"
#include "crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace cp_mapping_info
{
/// @brief Encode crypto provider mapping info to a flat string.
///
/// E.g.:
/// Given this input:
/// {{"/a/b/cp1", 1}, {"/a/b/cp2", 2}}
/// it will return this output:
/// "/a/b/cp1:1,/a/b/cp2:2,"
///
/// @returns A string with encoded info
inline core::String
Encode(const core::Map<core::String, ipc::crypto_providers::CryptoProviderId>& input)
{
    core::String result;
    for (auto& it: input)
    {
        static_cast<void>(result.append(it.first));
        result.push_back(':');
        // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        static_cast<void>(result.append(std::to_string(static_cast<uint16_t>(it.second))));
        result.push_back(',');
    }
    return result;
}

/// @brief Decode crypto provider mapping info from flat string
/// e.g.:
/// Given this input:
/// "/a/b/cp1:1,/a/b/cp2:2,"
/// it will return this output:
/// {{"/a/b/cp1", 1}, {"/a/b/cp2", 2}}
/// @returns A map from the encoded info
inline core::Result<core::Map<core::InstanceSpecifier, ipc::crypto_providers::CryptoProviderId>>
Decode(const core::StringView input)
{
    using Ret = core::Map<core::InstanceSpecifier, ipc::crypto_providers::CryptoProviderId>;

    Ret result;

    size_t prevComma = 0U;
    while (true)
    {
        // find comma
        const auto commaPos = input.find(',', prevComma);
        if (commaPos == core::String::npos)
        {
            break;
        }

        // get ispec:id entry
        const auto entry = input.substr(prevComma, commaPos - prevComma);

        // update next position
        prevComma = commaPos + 1U;

        // process entry
        const auto colonPos = entry.find(':');
        if (colonPos == core::String::npos)
        {
            CLOG_ERROR("invalid input: entry is missing separator");
            return core::Result<Ret>::FromError(CryptoErrc::kInvalidArgument);
        }

        const auto ispecStr = core::String(entry.substr(0U, colonPos));
        const auto idStr = core::String(entry.substr(colonPos + 1U));
        CLOG_INFO("ispec=%s", ispecStr.c_str());
        CLOG_INFO("id=%s", idStr.c_str());

        auto ispec = core::InstanceSpecifier::Create(ispecStr);
        if (!ispec)
        {
            CLOG_ERROR("invalid instance specifier string: %s", ispec.Error().Message().data());
            return core::Result<Ret>::FromError(ispec.Error());
        }

        ipc::crypto_providers::CryptoProviderId id = ipc::crypto_providers::PROVIDER_NOT_DEFINED;
        try
        {
            id = static_cast<ipc::crypto_providers::CryptoProviderId>(
                std::stoi(std::string(idStr.c_str())));
        }
        catch (const std::exception& e)
        {
            CLOG_ERROR("failed to decode int from '%s'", idStr.c_str());
            return core::Result<Ret>::FromError(CryptoErrc::kInvalidArgument);
        }

        static_cast<void>(result.emplace(*ispec, id));
    }

    return result;
}

} // namespace cp_mapping_info
} // namespace crypto
} // namespace ara

#endif
