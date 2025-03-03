// GENERATED FILE, DO NOT EDIT!

#include "AlgIdMapping.hpp"

#include <algorithm>

#include "ara/core/array.h"

#include "AlgId.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

namespace
{

struct Entry
{
    const char* Name{nullptr};
    CryptoAlgId Value{0UL};
};

const core::Array<Entry, static_cast<size_t>(CtxAlgId::kCtxAlgIdEnd) - 2U> kMapping{
    // clang-format off
    {
    {{range .}}{"{{.Name}}", {{.Value}}},
    {{end -}}
    }
    // clang-format on
};

} // namespace

CryptoAlgId AlgIdFromName(core::StringView primitiveName)
{
    const auto* it =
        std::find_if(kMapping.begin(), kMapping.end(), [primitiveName](Entry e) -> bool {
            return core::StringView{e.Name} == primitiveName;
        });
    if (it == kMapping.end())
    {
        return kAlgIdUndefined;
    }
    return it->Value;
}

core::StringView AlgNameFromId(CryptoAlgId algId)
{
    const auto* it = std::find_if(kMapping.begin(), kMapping.end(), [algId](Entry e) -> bool {
        return e.Value == algId;
    });
    if (it == kMapping.end())
    {
        return {};
    }
    return it->Name;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
