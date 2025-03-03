#include <functional>

#include "CertificateContainer.hpp"
#include "CertificateContainerFactory.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "config/CertConfigFactory.hpp"
#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace certstore
{
/* RULECHECKER_comment(8, 1, check_static_object_dynamic_initialization,
"even if in general, using non-const global and static variables obscures the true dependencies of \
an API, and makes the code more difficult to maintain, in this case it is ok as \
CertificateContainerFactory is a singleton design pattern, and GetInstance is the standard name \
for the getter method of a singleton class. therefore it is not less readable in this \
particular case", true) */
CertificateContainerFactory& CertificateContainerFactory::GetInstance()
{
    static CertificateContainerFactory instance;
    return instance;
}

ara::core::Result<std::reference_wrapper<ICertificateContainer>>
CertificateContainerFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const
{
    auto ksp = mCertContainerByCryptoProviderHandle.find(cryptoProviderHandle);
    if (ksp != mCertContainerByCryptoProviderHandle.end())
    {
        return std::ref(ksp->second);
    }

    return ara::core::Result<std::reference_wrapper<ICertificateContainer>>::FromError(
        CryptoErrc::kUnsupported);
}

bool CertificateContainerFactory::init(const std::string& certstorePathPrefix)
{
    bool returnValue = false;

    mCertContainer.emplace_back(std::make_unique<CertificateContainer>(*mMemoryManager,
                                                                       *mRamCertContainer,
                                                                       *mCertSlotManager,
                                                                       mConfig,
                                                                       *mCertLib,
                                                                       *mHandleUtils));
    static_cast<void>(mCertContainerByCryptoProviderHandle.insert(
        {ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER, *mCertContainer.back()}));

    auto result = mConfig.SetCertstorePrefixPath(certstorePathPrefix);
    if (result.HasValue())
    {
        returnValue = true;
    }

    return returnValue;
}
} // namespace certstore
} // namespace crypto
} // namespace svc
