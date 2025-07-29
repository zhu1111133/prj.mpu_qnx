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
const CryptoProviderId PROVIDER_NOT_DEFINED = 0U;
// clang-format off
{{range .Providers}}
const CryptoProviderId {{.Name}} = {{.Value}}U;
{{end}}
const CryptoProviderId PROVIDER_{{.EndLiteral.Name}} = {{.EndLiteral.Value}}U;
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
    const auto it = std::find_if(names.begin(), names.end(), [v](auto elem) -> bool {
        return core::StringView{elem} == v;
    });
    if (it == std::end(names))
    {
        return PROVIDER_NOT_DEFINED;
    }
    auto i = std::distance(names.begin(), it);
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
