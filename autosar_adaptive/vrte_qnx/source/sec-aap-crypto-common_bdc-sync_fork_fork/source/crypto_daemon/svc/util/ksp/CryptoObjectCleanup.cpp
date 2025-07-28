/// @copyright  2017-2023 Robert Bosch GmbH & DENSO Corporation. All rights reserved.

#include "util/ksp/CryptoObjectCleanup.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace util
{
namespace ksp
{
CryptoObjectCleanup::CryptoObjectCleanup(svc::crypto::ksp::IKeyStorageProvider& ksp, std::uint32_t objId):
    mKsp{ksp},
    mObjId{objId}
{
}

CryptoObjectCleanup::~CryptoObjectCleanup()
{
    // clang-format off
    // Initializing variable "res" without using braced-initialization {}.
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - The code respects definition of autosar rule
    const auto res = mKsp.DecrementRefCountCryptoObject(mObjId);
    // clang-format on
    if (!res)
    {
        LOG_ERROR << "could not decrement refcount:" << mObjId << res.Error().Message();
        return;
    }
}

} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc
