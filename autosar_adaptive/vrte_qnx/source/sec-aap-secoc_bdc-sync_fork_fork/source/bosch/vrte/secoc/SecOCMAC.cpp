//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/core/span.h"
#include "ara/core/vector.h"
#include "mutex"
#include "secoc/SecOcLogger.hpp"
#include <iostream>
#include <memory>
#include <secoc/SecOCMAC.hpp>

// Mutex variable is wrapped in a struct to avoid alignment issues with QNX ArmV8 compiler
// Preferred approach rather explicit alignment (via alignas):
// - If we set the alignment to 8, but for example need a stricter alignment on a different 
// - architecture will result in similar crash
// mCryptoLibMutex is then used for lock_guard variable 
// mLockCount is present and incremented to ensure compiler doesn't optimize it out
// mLockCount plays no role
struct SecOCMacLock
{
    unsigned long long int mLockCount;
    std::mutex mCryptoLibMutex;
};

static SecOCMacLock CRYPTO_LIB_MUTEX{};

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{

// private

// public
SecOCMac::SecOCMac(SecOCCryptoCfg& secocCryptoCfg):
    ISecOCMac{},
    mSecocCryptoCfg(secocCryptoCfg),
    mSymKey(nullptr),
    mMessageAuthnCtx(nullptr),
    mKeySlot(nullptr)

{
    std::lock_guard<std::mutex> lockCtor{CRYPTO_LIB_MUTEX.mCryptoLibMutex};
    CRYPTO_LIB_MUTEX.mLockCount += 1U;
    LOG_DEBUG << CRYPTO_LIB_MUTEX.mLockCount;

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyStResult = ara::crypto::LoadKeyStorageProvider();

    if (nullptr == keyStResult)
    {
        LOG_ERROR << "Failed to Load KSP , nullptr\n";
        return;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto slotInstSpecifierResult = ara::core::InstanceSpecifier::Create(secocCryptoCfg.keySlot);

    if (!slotInstSpecifierResult.HasValue())
    {
        LOG_ERROR << "Failed to InstanceSpecifier::Create (key slot)\n";
        return;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotInstanceSpecifier = slotInstSpecifierResult.Value();
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotResult = keyStResult->LoadKeySlot(keySlotInstanceSpecifier, ara::crypto::FunctionalCluster::kAraCom);
    if (!keySlotResult.HasValue())
    {
        LOG_ERROR << "Failed to LoadKeySlot\n";
        return;
    }

    /* In order to be fully compatible with the current Impl,
     * we still support the approach to load the CryptoProvider
     * via the passed ISpec, if however it is empty, we load it
     * via the KeySlot::MyProvider API.
     *
     * Our new Ctor, hereby does not allow passing the CryptoProvider
     * ISpec, thus it will always be empty using the new Ctor.
     *
     * This impl can be removed, once we deprecate the
     * Ctors with explicit CryptoProvider ISpec
    */
    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider{nullptr};
    if(secocCryptoCfg.cryptoProvider.empty())
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: A variable of type auto shall not be initialized using {} as per A8-5-3
        auto cryptoProviderResult = keySlotResult.Value()->MyProvider();
        if (!cryptoProviderResult.HasValue())
        {
            LOG_ERROR << "Failed to load CryptoProvider from KeySlot\n";
            return;
        }
        cryptoProvider = std::move(cryptoProviderResult).Value();
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: A variable of type auto shall not be initialized using {} as per A8-5-3
        auto providerInstSpecifierResult = ara::core::InstanceSpecifier::Create(secocCryptoCfg.cryptoProvider.c_str());
        if (!providerInstSpecifierResult.HasValue())
        {
            LOG_ERROR << "Failed to InstanceSpecifier::Create" << secocCryptoCfg.cryptoProvider.c_str() << "\n";
            return;
        }
        cryptoProvider = ara::crypto::LoadCryptoProvider(providerInstSpecifierResult.Value());
    }

    if (nullptr == cryptoProvider)
    {
        LOG_ERROR << "Failed to load CryptoProvider\n";
        return;
    }

    // this is not working because the assigment operator has been deleted. use std::move to
    // workaround this
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiResult = keySlotResult.Value()->Open(false, false);
    if (!ioiResult.HasValue())
    {
        LOG_ERROR << "Failed to mKeySlot->Open\n";
        return;
    }

    const ara::crypto::IOInterface::Uptr& ioi {ioiResult.Value()};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto symKeyResult = cryptoProvider->LoadSymmetricKey(*ioi);
    if (!symKeyResult.HasValue())
    {
        LOG_ERROR << "Failed toLoadSymmetricKey\n";
        return;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto cmacAlgId = cryptoProvider->ConvertToAlgId(secocCryptoCfg.authAlgo);

    // TODO: error handling not implemented in crypto. call will crash if invalid parameters WI
    // 8742
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto messageAuthnCtxResult = cryptoProvider->CreateMessageAuthCodeCtx(cmacAlgId);
    if (!messageAuthnCtxResult.HasValue())
    {
        LOG_ERROR << "Failed CreateMessageAuthCodeCtx\n";
        return;
    }
    mKeySlot = std::move(keySlotResult).Value();
    mSymKey = std::move(symKeyResult).Value();
    mMessageAuthnCtx = std::move(messageAuthnCtxResult).Value();
}

SecOcStatusResult SecOCMac::SecOCGenerateMAC(ara::core::Span<uint8_t> authenticMsg,
                                             ara::core::Span<uint8_t> securedMsg)
{
    std::lock_guard<std::mutex> lockGenMAC{CRYPTO_LIB_MUTEX.mCryptoLibMutex};
    SecOcStatusResult retCode {SecOcStatusResult::kSecOcVerificationSuccess};

    // TODO: collect error of crypto returns and forward them to caller in the return?
    ara::crypto::ReadOnlyMemRegion securedMsgMemRegion{authenticMsg.data(), authenticMsg.size()};

    mMessageAuthnCtx->SetKey(*mSymKey, ara::crypto::CryptoTransform::kMacGenerate);

    mMessageAuthnCtx->Start();

    mMessageAuthnCtx->Update(ara::crypto::ReadOnlyMemRegion(securedMsgMemRegion));
    mMessageAuthnCtx->Finish(false);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = mMessageAuthnCtx->GetDigest();
    if (!result.HasValue())
    {
        retCode = SecOcStatusResult::kSecOcVerificationFailure;
        LOG_ERROR << "Failed GetDigest operation\n";
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto authenticator = result.Value();
        if (authenticator.size() < securedMsg.size())
        {
            retCode = SecOcStatusResult::kSecOcVerificationFailure;
        }
        else
        {
            // Copy the generated CMAC to the securedMsg buffer
            for (size_t i {0U}; i < securedMsg.size(); i++)
            {
                securedMsg[i] = static_cast<uint8_t>(authenticator[i]);
            }
        }
    }
    return retCode;
}

SecOcStatusResult SecOCMac::SecOCVerifyMAC(ara::core::Span<uint8_t> pAuthExpected,
                                           ara::core::Span<uint8_t> pDataToAuthenticator)
{
    std::lock_guard<std::mutex> lockVerifyMAC{CRYPTO_LIB_MUTEX.mCryptoLibMutex};
    SecOcStatusResult retCode {SecOcStatusResult::kSecOcVerificationSuccess};

    // TODO: collect error of crypto returns and forward them to caller in the return?
    ara::crypto::ReadOnlyMemRegion securedMsgMemRegion{pDataToAuthenticator.data(),
                                                       pDataToAuthenticator.size()};

    mMessageAuthnCtx->SetKey(*mSymKey, ara::crypto::CryptoTransform::kMacGenerate);

    mMessageAuthnCtx->Start();

    mMessageAuthnCtx->Update(ara::crypto::ReadOnlyMemRegion(securedMsgMemRegion));
    mMessageAuthnCtx->Finish(false);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto result = mMessageAuthnCtx->GetDigest();

    if (!result.HasValue())
    {
        retCode = SecOcStatusResult::kSecOcVerificationFailure;
        LOG_ERROR << "Failed GetDigest operation\n";
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto authenticator = result.Value();
        // TODO: can we get this logic below from crypto?
        if (authenticator.size() < pAuthExpected.size())
        {
            retCode = SecOcStatusResult::kSecOcVerificationFailure;
        }
        else
        {
            for (size_t i {0U}; i < pAuthExpected.size(); ++i)
            {
                // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                auto rVal = static_cast<ara::core::Byte>(pAuthExpected[i]);
                if (authenticator[i] != rVal)
                {
                    retCode = SecOcStatusResult::kSecOcVerificationFailure;
                }
            }
        }
    }
    return retCode;
}

SecOCMac::operator bool() const
{
    static bool ret {true};
    // do error checking for configuration
    // check crypto config
    if (nullptr != this->mKeySlot)
    {
        ret = true;
    }
    else
    {
        ret = false;
    }
    if (nullptr != this->mSymKey)
    {
        ret = true;
    }
    else
    {
        ret = false;
    }
    if (this->mMessageAuthnCtx)
    {
        ret = true;
    }
    else
    {
        ret = false;
    }

    return ret;
}

} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch
