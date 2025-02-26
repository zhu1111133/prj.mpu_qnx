/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "Globals.hpp"

#include <limits>

#include "util/UUID.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

Globals& Globals::Get()
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static Globals inst{};
    return inst;
}

Globals::Globals()
{
    ara::crypto::daemon::util::uuid::GenerateUid(mGeneratorUid.mQwordMs,
                                                 mGeneratorUid.mQwordLs,
                                                 true);
}

ara::crypto::CryptoObjectUid Globals::NextCOUID()
{
    ara::crypto::CryptoObjectUid couid{};
    couid.mGeneratorUid = mGeneratorUid;
    couid.mVersionStamp = NextVersion();
    return couid;
}

ara::crypto::Guid Globals::GeneratorUID() const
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

std::uint64_t Globals::Version() const
{
    return mVersion.WithShared([](auto v) -> uint64_t { return v; });
}

void Globals::SetVersion(std::uint64_t version)
{
    mVersion.WithUnique([version](auto& v) -> void { v = version; });
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
