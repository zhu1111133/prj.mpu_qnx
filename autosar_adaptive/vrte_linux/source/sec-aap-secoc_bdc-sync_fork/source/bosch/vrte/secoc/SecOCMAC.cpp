/// @file SecOCMAC.cpp
/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/core/span.h"
#include "ara/core/vector.h"
#include <iostream>
#include <memory>
#include <secoc/SecOCMAC.hpp>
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
SecOCMac::SecOCMac(SecOCCryptoCfg& secocCryptoCfg, std::shared_ptr<ISecOCUtils> utils):
    ISecOCMac{},
    mSecocCryptoCfg(secocCryptoCfg),
    mSymKey(nullptr),
    mMessageAuthnCtx(nullptr),
    mKeySlot(nullptr),
    m_utils(utils),
    mLogger{sec::logging::SecOCLogger::GetLogger()}

{
  auto keyStResult = ara::crypto::LoadKeyStorageProvider();

  if (nullptr == keyStResult)
  {
    mLogger.LogError() << "Failed to Load KSP , nullptr\n";
    return;
  }
  auto providerInstSpecifierResult =
      ara::core::InstanceSpecifier::Create(static_cast<ara::core::StringView>(secocCryptoCfg.cryptoProvider));

    if (!providerInstSpecifierResult.HasValue())
    {
        mLogger.LogError() << "Failed to InstanceSpecifier::Create (provider)\n";
        return;
    }

    auto cryptoProviderInstanceSpecifier = providerInstSpecifierResult.Value();

    ara::crypto::cryp::CryptoProvider::Uptr cryptoProvider =
        ara::crypto::LoadCryptoProvider(cryptoProviderInstanceSpecifier);

    if (nullptr == cryptoProvider)
    {
        mLogger.LogError() << "Failed to LoadCryptoProvider\n";
        return;
    }

    auto slotInstSpecifierResult = ara::core::InstanceSpecifier::Create(
        static_cast<ara::core::StringView>(secocCryptoCfg.keySlot));

    if (!slotInstSpecifierResult.HasValue())
    {
        mLogger.LogError() << "Failed to InstanceSpecifier::Create (key slot)\n";
        return;
    }

  auto keySlotInstanceSpecifier = slotInstSpecifierResult.Value();
  auto keySlotResult            = keyStResult->LoadKeySlot(keySlotInstanceSpecifier);
  if (!keySlotResult.HasValue())
  {
    mLogger.LogError() << "Failed to LoadKeySlot\n";
    return;
  }

    // this is not working because the assigment operator has been deleted. use std::move to
    // workaround this
    auto ioiResult = keySlotResult.Value()->Open(false, false);
    if (!ioiResult.HasValue())
    {
        mLogger.LogError() << "Failed to mKeySlot->Open\n";
        return;
    }

    const ara::crypto::IOInterface::Uptr& ioi = ioiResult.Value();
    auto symKeyResult = cryptoProvider->LoadSymmetricKey(*ioi);
    if (!symKeyResult.HasValue())
    {
        mLogger.LogError() << "Failed toLoadSymmetricKey\n";
        return;
    }

    auto cmacAlgId = cryptoProvider->ConvertToAlgId(
        static_cast<ara::core::StringView>((secocCryptoCfg.authAlgo)));

    // TODO: error handling not implemented in crypto. call will crash if invalid parameters WI 8742
    auto messageAuthnCtxResult = cryptoProvider->CreateMessageAuthCodeCtx(cmacAlgId);
    if (!messageAuthnCtxResult.HasValue())
    {
        mLogger.LogError() << "Failed CreateMessageAuthCodeCtx\n";
        return;
    }
    mKeySlot = std::move(keySlotResult).Value();
    mSymKey = std::move(symKeyResult).Value();
    mMessageAuthnCtx = std::move(messageAuthnCtxResult).Value();
}

ara::com::secoc::VerificationStatusResult
SecOCMac::SecOCGenerateMAC(ara::core::Span<uint8_t> authenticMsg,
                           ara::core::Span<uint8_t> securedMsg)
{
    ara::com::secoc::VerificationStatusResult retCode =
        ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

    // TODO: collect error of crypto returns and forward them to caller in the return?
    ara::crypto::ReadOnlyMemRegion securedMsgMemRegion(authenticMsg.data(), authenticMsg.size());

    mMessageAuthnCtx->SetKey(*mSymKey, ara::crypto::CryptoTransform::kMacGenerate);

    mMessageAuthnCtx->Start();

    mMessageAuthnCtx->Update(ara::crypto::ReadOnlyMemRegion(securedMsgMemRegion));
    mMessageAuthnCtx->Finish(false);

    auto result = mMessageAuthnCtx->GetDigest();
    if (!result.HasValue())
    {
        retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
        mLogger.LogError() << "Failed GetDigest operation\n";
    }
    else
    {
        auto authenticator = result.Value();
        if (authenticator.size() < securedMsg.size())
        {
            retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
        }
        else
        {
            // Copy the generated CMAC to the securedMsg buffer
            for (size_t i = 0U; i < securedMsg.size(); i++)
            {
                securedMsg[i] = static_cast<uint8_t>(authenticator[i]);
            }
        }
    }
    return retCode;
}

ara::com::secoc::VerificationStatusResult
SecOCMac::SecOCVerifyMAC(ara::core::Span<uint8_t> pAuthExpected,
                         ara::core::Span<uint8_t> pDataToAuthenticator)
{
    ara::com::secoc::VerificationStatusResult retCode =
        ara::com::secoc::VerificationStatusResult::kSecOcVerificationSuccess;

    // TODO: collect error of crypto returns and forward them to caller in the return?
    ara::crypto::ReadOnlyMemRegion securedMsgMemRegion(pDataToAuthenticator.data(),
                                                       pDataToAuthenticator.size());

    mMessageAuthnCtx->SetKey(*mSymKey, ara::crypto::CryptoTransform::kMacGenerate);

    mMessageAuthnCtx->Start();

    mMessageAuthnCtx->Update(ara::crypto::ReadOnlyMemRegion(securedMsgMemRegion));
    mMessageAuthnCtx->Finish(false);

    auto result = mMessageAuthnCtx->GetDigest();

    if (!result.HasValue())
    {
        retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
        mLogger.LogError() << "Failed GetDigest operation\n";
    }
    else
    {
        auto authenticator = result.Value();
        // TODO: can we get this logic below from crypto?
        if (authenticator.size() < pAuthExpected.size())
        {
            retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
        }
        else
        {
            for (size_t i = 0U; i < pAuthExpected.size(); ++i)
            {
                auto rVal = static_cast<ara::core::Byte>(pAuthExpected[i]);
                if (authenticator[i] != rVal)
                {
                    retCode = ara::com::secoc::VerificationStatusResult::kSecOcVerificationFailure;
                }
            }
        }
    }
    return retCode;
}

SecOCMac::operator bool() const
{
    static bool ret = true;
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
