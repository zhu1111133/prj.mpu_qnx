/*
 * KeyEncapsulatorPublicCtxImpl.cpp
 *
 *  Created on: Aug 21, 2019
 *      Author: silvi
 */

#include "KeyEncapsulatorPublicCtxImpl.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
KeyEncapsulatorPublicCtxImpl::KeyEncapsulatorPublicCtxImpl(AlgId iAlgId,
                                                           CryptoProvider* cryptoProvider,
                                                           ipc::Connection::Uptr&& conn) noexcept:
    KeyEncapsulatorPublicCtx(),
    m_KeyingDataByteSize(0),
    m_KeyLength(0),
    m_IsKeyingDataAvailable(false),
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<KeyEncapsulatorPublicCtxHandler>((std::move(conn)))),
    m_errorHandler(
        std::make_unique<ErrorHandlerKeyEncapsulatorPublicCtx>(iAlgId, *m_ExtensionService)),
    m_Provider(cryptoProvider)
{
    m_ExtensionService->getServiceData().setAllowedFlags(kAllowKeyExporting);
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr KeyEncapsulatorPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

bool KeyEncapsulatorPublicCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService->getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyEncapsulatorPublicCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

core::Result<void> KeyEncapsulatorPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    DEF_FUN_LOG

    auto err = m_errorHandler->ValidateSetKey(key);

    if (!err)
    {
        return err;
    }

    ipc::ReqID aReqID{ipc::ReqID::KeyEncapsulateSetKey};
    auto setKeyRes = m_handler->setKey(aReqID, key.GetObjectId().mHandleId);
    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        LOG_ERROR("SetKey failed: ", setKeyRes.Error().Message());
        return setKeyRes;
    }

    m_ExtensionService->getServiceData().setKeyAvailable(keyAvailable);
    m_ExtensionService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    // payload size is in byte -> ExtensionService reports key size in bit
    m_ExtensionService->getServiceData().setKeyLength(key.GetPayloadSize() * 8U);
    m_KeyLength = key.GetPayloadSize();

    return {};
}

core::Result<void> KeyEncapsulatorPublicCtxImpl::Reset() noexcept
{
    return {};
}

std::size_t KeyEncapsulatorPublicCtxImpl::GetKekEntropy() const noexcept
{
    return 0U;
}

std::size_t KeyEncapsulatorPublicCtxImpl::GetEncapsulatedSize() const noexcept
{
    std::size_t encapsulatedSize = 0U;

    if (m_ExtensionService->IsKeyAvailable() && m_IsKeyingDataAvailable)
    {
        std::size_t calculatedSz = m_KeyingDataByteSize;
        while (calculatedSz % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
        {
            ++calculatedSz;
        }

        encapsulatedSize = (m_ExtensionService->GetActualKeyBitLength() / 8U) + calculatedSz +
                           api::utils::AES_KEYWRAP_BLOCK_SIZE;
    }
    return encapsulatedSize;
}

core::Result<void>
KeyEncapsulatorPublicCtxImpl::AddKeyingData(const RestrictedUseObject& keyingData) noexcept
{
    auto err = m_errorHandler->ValidateAddKeyingData(keyingData);

    if (!err)
    {
        return err;
    }
    auto res = m_handler->addKeyingData(keyingData.GetObjectId().mHandleId);
    if (!res)
    {
        return res;
    }

    m_IsKeyingDataAvailable = true;
    m_KeyingDataByteSize = keyingData.GetPayloadSize();

    return {};
}

core::Result<ara::core::Vector<core::Byte>>
KeyEncapsulatorPublicCtxImpl::Encapsulate(KeyDerivationFunctionCtx& kdf,
                                          CryptoAlgId kekAlgId) const noexcept
{
    auto err = m_errorHandler->ValidateEncapsulate(kdf, kekAlgId, m_IsKeyingDataAvailable);
    if (!err)
    {
        return err;
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through KeyDerivationFunctionCtxImpl.", true)
    // clang-format on
    auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(&kdf)->GetConnectionID();
    return m_handler->encapsulate(api::utils::kEncapsulateRngSize, kdfId, kekAlgId);
}

CryptoProvider& KeyEncapsulatorPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
