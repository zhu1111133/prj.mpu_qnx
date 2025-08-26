/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "DecryptorPrivateCtxImpl.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "EncryptorDecryptorCtxHandler.hpp"
#include "ObjectAllocator.hpp"
#include "base_id_types.h"
namespace ara
{
namespace crypto
{
namespace cryp
{
DecryptorPrivateCtxImpl::DecryptorPrivateCtxImpl(AlgId iAlgId,
                                                 CryptoProvider* cryptoProvider,
                                                 ipc::Connection::Uptr&& conn) noexcept:
    DecryptorPrivateCtx(),
    m_CryptoService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_CryptoService},
    m_Provider{cryptoProvider}
{
    m_CryptoService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

//----------Inherited member functions
bool DecryptorPrivateCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService.getServiceData().isKeyAvailable();
}

CryptoPrimitiveId::Uptr DecryptorPrivateCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

CryptoService::Uptr DecryptorPrivateCtxImpl::GetCryptoService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<CryptoServiceImpl>(m_CryptoService.getServiceData().getAlgId());
    m_CryptoService.getServiceData().setKeyAvailable(m_CryptoService.IsKeyAvailable());
    m_CryptoService.getServiceData().setActualKeyCOUID(m_CryptoService.GetActualKeyCOUID());
    m_CryptoService.getServiceData().setBlockSize(m_CryptoService.GetBlockSize());

    return service;
}

core::Result<void> DecryptorPrivateCtxImpl::SetKey(const PrivateKey& key) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateSetKey(key.GetAllowedUsage(), kAllowDataDecryption);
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

core::Result<void> DecryptorPrivateCtxImpl::Reset() noexcept
{
    m_CryptoService.getServiceData().setKeyAvailable(false);
    return core::Result<void>::FromValue();
}

core::Result<core::Vector<core::Byte>>
DecryptorPrivateCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateProcessBlock(IsInitialized(), suppressPadding, in.size());
    if (!err)
    {
        return err;
    }

    bool withPadding{false};

    if (m_PrimitiveId.GetPrimitiveId() == CtxAlgId::DEC_RSA_2048_PKCS1_v1_5)
    {
        withPadding = !suppressPadding;
    }

    return m_handler.ProcessBlock(in, withPadding);
}

CryptoProvider& DecryptorPrivateCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* DecryptorPrivateCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void DecryptorPrivateCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
