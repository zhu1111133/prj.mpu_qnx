#include "Globals.hpp"

#include <limits>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
Globals& Globals::Get()
{
    static Globals inst{};
    return inst;
}

Globals::Globals()
{
    // generate a UUID and store in mGeneratorUid keystore::UUID::GetInstance().GenerateUid(mGeneratorUid.mQwordMs, mGeneratorUid.mQwordLs, true);
}

ara::crypto::Guid Globals::GeneratorUID()
{
    return mGeneratorUid;
}

std::uint64_t Globals::NextVersion()
{
    return mVersion.WithUnique([](auto& v) -> uint64_t {
        if (v == std::numeric_limits<std::uint64_t>::max())
        {
            v = 0U;
        }
        else
        {
            ++v;
        }
        return v;
    });
}

std::uint64_t Globals::Version()
{
    return mVersion.WithShared([](auto v) -> uint64_t { return v; });
}

void Globals::SetVersion(std::uint64_t version)
{
    mVersion.WithUnique([version](auto& v) -> void { v = version; });
}

std::uint16_t Globals::GetMyProviderId()
{
    return myProviderId;
}

void Globals::SetMyProviderId(const std::uint16_t providerId)
{
    myProviderId = providerId;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
