/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_IPC_INC_CRYPTO_PROVIDERS_IDS_HPP
#define CRYPTO_IPC_INC_CRYPTO_PROVIDERS_IDS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

#include "ara/core/string_view.h"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace crypto_providers
{
using CryptoProviderId = uint16_t;
const CryptoProviderId PROVIDER_NOT_DEFINED{0U};
// clang-format off
{{range .Providers}}
const CryptoProviderId {{.Name}} { {{.Value}}U };
{{end}}
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in CryptoProvidersIds.Hpp - PWI #49860
const CryptoProviderId PROVIDER_{{.EndLiteral.Name}} { {{.EndLiteral.Value}}U };

// coverity[autosar_cpp14_m3_4_1_violation] public constant
const CryptoProviderId DEFAULT_PROVIDER{ {{.DefaultProvider}} };
// clang-format on

inline CryptoProviderId ServiceProviderFromString(core::StringView v)
{
    static std::array<const char*, PROVIDER_END> names{
        // clang-format off
        {
        "PROVIDER_NOT_DEFINED",
        {{- range .Providers}}
        "{{.Name}}",
        {{end -}}
        }
        // clang-format on
    };
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto it = std::find_if(names.begin(), names.end(), [v](auto elem) -> bool {
        return core::StringView{elem} == v;
    });
    if (it == std::end(names))
    {
        return PROVIDER_NOT_DEFINED;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto i = std::distance(names.begin(), it);
    // coverity[autosar_cpp14_a4_7_1_violation] cannot lead to data loss
    return static_cast<CryptoProviderId>(i);
}

inline const char* ServiceProviderToString(CryptoProviderId v)
{
    if (v == PROVIDER_NOT_DEFINED)
    {
        return "PROVIDER_NOT_DEFINED";
    }

    // clang-format off
    {{- range .Providers}}
    if (v == {{.Name}})
    {
        return "{{.Name}}";
    }
    {{- end}}
    // clang-format on

    return "unknown";
}

} // namespace crypto_providers
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
