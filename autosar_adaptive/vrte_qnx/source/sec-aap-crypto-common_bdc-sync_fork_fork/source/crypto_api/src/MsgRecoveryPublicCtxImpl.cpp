/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "MsgRecoveryPublicCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
MsgRecoveryPublicCtxImpl::MsgRecoveryPublicCtxImpl(AlgId iAlgId,
                                                   CryptoProvider* cryptoProvider,
                                                   ipc::Connection::Uptr&& conn) noexcept:
    MsgRecoveryPublicCtx(),
    m_AlgId(iAlgId),
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_Provider{cryptoProvider},
    m_ErrorHandler{m_AlgId, m_ExtensionService}
{
    m_ExtensionService.getServiceData().setAllowedFlags(kAllowVerification);
}

//----------Inherited member functions
CryptoPrimitiveId::Uptr MsgRecoveryPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

bool MsgRecoveryPublicCtxImpl::IsInitialized() const noexcept
{
    return m_ExtensionService.IsKeyAvailable();
}

ExtensionService::Uptr MsgRecoveryPublicCtxImpl::GetExtensionService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<ExtensionServiceImpl>(m_AlgId);
    service->getServiceData().setAllowedFlags(m_ExtensionService.GetAllowedUsage());
    service->getServiceData().setKeyAvailable(m_ExtensionService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_ExtensionService.GetActualKeyCOUID());

    return service;
}

core::Result<void> MsgRecoveryPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateSetKey(key);
    if (!errResult)
    {
        return errResult;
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

    return core::Result<void>::FromValue();
}

core::Result<void> MsgRecoveryPublicCtxImpl::Reset() noexcept
{
    m_ExtensionService.getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

std::size_t MsgRecoveryPublicCtxImpl::GetMaxInputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

std::size_t MsgRecoveryPublicCtxImpl::GetMaxOutputSize(bool suppressPadding) const noexcept
{
    static_cast<void>(
        suppressPadding); // static_cast added to avoid SCA warnings (unused_parameter)

    return api::utils::RSA_KEY_SIZE_256 - api::utils::AES_BLOCK_SIZE_16;
}

core::Result<core::Vector<core::Byte>>
MsgRecoveryPublicCtxImpl::DecodeAndVerify(ReadOnlyMemRegion in) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateDecodeAndVerify(in.size());
    if (!errResult)
    {
        return errResult;
    }
    return m_handler.msgRecovery(in);
}

CryptoProvider& MsgRecoveryPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* MsgRecoveryPublicCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void MsgRecoveryPublicCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
