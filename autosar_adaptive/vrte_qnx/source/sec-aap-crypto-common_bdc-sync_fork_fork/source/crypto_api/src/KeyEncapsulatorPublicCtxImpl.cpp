/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "KeyEncapsulatorPublicCtxImpl.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "ObjectAllocator.hpp"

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
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_errorHandler{iAlgId, m_ExtensionService},
    m_Provider(cryptoProvider)
{
    m_ExtensionService.getServiceData().setAllowedFlags(kAllowKeyExporting);
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr KeyEncapsulatorPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool KeyEncapsulatorPublicCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.getServiceData().isKeyAvailable();
}

ExtensionService::Uptr KeyEncapsulatorPublicCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service =
        std::make_unique<ExtensionServiceImpl>(m_ExtensionService.getServiceData().getAlgId());
    service->getServiceData().setAllowedFlags(m_ExtensionService.GetAllowedUsage());
    service->getServiceData().setKeyAvailable(m_ExtensionService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_ExtensionService.GetActualKeyCOUID());
    service->getServiceData().setKeyLength(m_ExtensionService.GetActualKeyBitLength());

    return service;
}

core::Result<void> KeyEncapsulatorPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_errorHandler.ValidateSetKey(key);

    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_ExtensionService.getServiceData().setKeyAvailable(true);
    m_ExtensionService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    // payload size is in byte -> ExtensionService reports key size in bit
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE] overflow not possible since is checked here - PWI #63944
    if((key.GetPayloadSize() * 8U) < key.GetPayloadSize())
    // clang-format on
    {
        return core::Result<void>::FromError(CryptoErrc::kAboveBoundary);
    }
    m_ExtensionService.getServiceData().setKeyLength(
        static_cast<std::size_t>(key.GetPayloadSize() * 8U));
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
    if (!m_ExtensionService.IsKeyAvailable() || !m_IsKeyingDataAvailable)
    {
        return 0U;
    }
    return (m_ExtensionService.GetActualKeyBitLength() / 8U) + m_KeyingDataByteSize +
           api::utils::AES_KEYWRAP_BLOCK_SIZE;
}

core::Result<void>
KeyEncapsulatorPublicCtxImpl::AddKeyingData(const RestrictedUseObject& keyingData) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_errorHandler.ValidateAddKeyingData(keyingData);

    if (!err)
    {
        return err;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_handler.addKeyingData(keyingData.GetObjectId().mHandleId);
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_errorHandler.ValidateEncapsulate(kdf, kekAlgId, m_IsKeyingDataAvailable);
    if (!err)
    {
        return err;
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_polymorphic_downcast, "Required because the ID from GetConnectionID() can only be obtained through KeyDerivationFunctionCtxImpl.", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto kdfId = static_cast<KeyDerivationFunctionCtxImpl*>(&kdf)->GetConnectionID();
    return m_handler.encapsulate(kdfId, kekAlgId);
}

CryptoProvider& KeyEncapsulatorPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeyEncapsulatorPublicCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void KeyEncapsulatorPublicCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
