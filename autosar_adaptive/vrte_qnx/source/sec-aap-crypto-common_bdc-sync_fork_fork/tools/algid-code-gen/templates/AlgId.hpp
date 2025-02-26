/// @copyright 2022 DENSO CORPORATION. All rights reserved.

// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_API_INC_ALGID_HPP
#define CRYPTO_API_INC_ALGID_HPP

#include <cstddef>
#include <cstdint>

#include "ara/crypto/common/base_id_types.h"

namespace ara
{
namespace crypto
{

namespace KeyAlgId
{

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kKeyAlgIdStart {0U} ;
{{range .AlgorithmsForKeys -}}
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId {{.Name}} { {{.Value}}U };
{{end}}
// clang-format on

} // namespace KeyAlgId

namespace CtxAlgId
{

// CtxAlgId constants start where the KeyAlgId ends to avoid duplicates

// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kCtxAlgIdStart  {KeyAlgId::kKeyAlgIdEnd};
{{range .AlgorithmsForContexts}}
// {{.Category -}}
{{range .Primitives}}
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId {{.Name}} { {{.Value}}U };
{{- end}}
{{end}}
// coverity[autosar_cpp14_m3_4_1_violation] Public constants which may be used from many places
constexpr CryptoAlgId kCtxAlgIdEnd { {{.CtxAlgIdEnd}}U };

// clang-format on

} // namespace CtxAlgId

constexpr bool IsValidKeyAlgId(CryptoAlgId id)
{
    return ((id > KeyAlgId::kKeyAlgIdStart) && (id < KeyAlgId::kKeyAlgIdEnd));
}

constexpr bool IsValidCtxAlgId(CryptoAlgId id)
{
    return ((id > CtxAlgId::kCtxAlgIdStart) && (id < CtxAlgId::kCtxAlgIdEnd));
}

constexpr bool IsValidAlgId(CryptoAlgId id)
{
    return IsValidKeyAlgId(id) || IsValidCtxAlgId(id);
}

// clang-format off
{{range .AlgorithmsForContexts}}
constexpr bool Is{{.Category}}CtxAlgId(CryptoAlgId id)
{
    {{if .Primitives}}
    return false
    {{range .Primitives}}
    || (id == CtxAlgId::{{.Name}})
    {{end -}}
    ;
    {{else}}
    static_cast<void>(id);
    return false;
    {{end}}
}
{{end}}
// clang-format on

} // namespace crypto
} // namespace ara

#endif
