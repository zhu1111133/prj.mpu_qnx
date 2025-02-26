/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "EncryptorPublicCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectAllocator.hpp"
#include "base_id_types.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
EncryptorPublicCtxImpl::EncryptorPublicCtxImpl(AlgId iAlgId,
                                               CryptoProvider* cryptoProvider,
                                               ipc::Connection::Uptr&& conn) noexcept:
    EncryptorPublicCtx(),
    m_CryptoService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_CryptoService},
    m_Provider{cryptoProvider}
{
    m_CryptoService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

//----------Inherited member functions
bool EncryptorPublicCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService.getServiceData().isKeyAvailable();
}

CryptoService::Uptr EncryptorPublicCtxImpl::GetCryptoService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<CryptoServiceImpl>(m_CryptoService.getServiceData().getAlgId());
    m_CryptoService.getServiceData().setKeyAvailable(m_CryptoService.IsKeyAvailable());
    m_CryptoService.getServiceData().setActualKeyCOUID(m_CryptoService.GetActualKeyCOUID());
    m_CryptoService.getServiceData().setBlockSize(m_CryptoService.GetBlockSize());

    return service;
}

CryptoPrimitiveId::Uptr EncryptorPublicCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<void> EncryptorPublicCtxImpl::SetKey(const PublicKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSetKey(kAllowDataEncryption, key.GetAllowedUsage());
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

    m_CryptoService.getServiceData().setKeyAvailable(true);
    m_CryptoService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<void> EncryptorPublicCtxImpl::Reset() noexcept
{
    m_CryptoService.getServiceData().setKeyAvailable(false);
    return {};
}

core::Result<core::Vector<core::Byte>>
EncryptorPublicCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateProcessBlock(IsInitialized(), suppressPadding, in.size());
    if (!err)
    {
        return err;
    }

    bool withPadding{false};

    switch (m_PrimitiveId.GetPrimitiveId())
    {
    case CtxAlgId::ENC_RSA_2048:
        withPadding = false;
        break;
    case CtxAlgId::ENC_RSA_2048_PKCS1_v1_5:
        withPadding = !suppressPadding;
        break;
    }
    return m_handler.ProcessBlock(in, withPadding);
}

CryptoProvider& EncryptorPublicCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* EncryptorPublicCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void EncryptorPublicCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
