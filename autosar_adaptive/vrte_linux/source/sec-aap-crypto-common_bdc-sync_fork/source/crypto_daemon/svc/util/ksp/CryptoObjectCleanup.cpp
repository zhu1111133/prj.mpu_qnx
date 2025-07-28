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
CryptoObjectCleanup::CryptoObjectCleanup(keystore::IKeyStorageProvider& ksp, std::uint32_t objId):
    mKsp{ksp},
    mObjId{objId}
{
}

CryptoObjectCleanup::~CryptoObjectCleanup()
{
    auto res = mKsp.DecrementRefCountCryptoObject(mObjId);
    if (!res)
    {
        CLOG_ERROR("could not decrement refcount for obj %u: %s",
                   mObjId,
                   res.Error().Message().data());
        return;
    }
}
} // namespace ksp
} // namespace util
} // namespace crypto
} // namespace svc
