//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
    static CertificateContainerFactory instance{};
    return instance;
}

ara::core::Result<std::reference_wrapper<ICertificateContainer>>
CertificateContainerFactory::Get(ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    // In a strict sense the parameter to this function is not initialized by
    // the caller, since there is no provider selection supported. To circumvent
    // this, the caller always sets provider to WOLFCRYPT_PROVIDER which is the
    // only provider which supports the certificate implementation at the moment.
    // But the hardcoded usage of WOLFCRYPT_PROVIDER is not longer allowed and
    // substituted by a symbolic redefinition to DEFAULT_PROVIDER.
    // 
    // In the future the certificate implementation will support multiple
    // providers and the implementation.
    ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderId{provider};
    if (cryptoProviderId == ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        cryptoProviderId = ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ksp = mCertContainerByCryptoProviderHandle.find(cryptoProviderId);
    if (ksp != mCertContainerByCryptoProviderHandle.end())
    {
        return std::ref(ksp->second);
    }

    return ara::core::Result<std::reference_wrapper<ICertificateContainer>>::FromError(
        CryptoErrc::kUnsupported);
}

bool CertificateContainerFactory::init(const std::string& certstorePathPrefix)
{
    bool returnValue{false};

    mCertContainer.emplace_back(std::make_unique<CertificateContainer>(*mMemoryManager,
                                                                       *mRamCertContainer,
                                                                       *mCertSlotManager,
                                                                       mConfig,
                                                                       *mCertLib,
                                                                       *mHandleUtils));
    static_cast<void>(mCertContainerByCryptoProviderHandle.insert(
        {ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER, *mCertContainer.back()}));
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = mConfig.SetCertstorePrefixPath(certstorePathPrefix);
    if (result.HasValue())
    {
        returnValue = true;
    }

    result = mConfig.Parse();
    if (result.HasValue())
    {
        returnValue = true;
    }

    return returnValue;
}
} // namespace certstore
} // namespace crypto
} // namespace svc
