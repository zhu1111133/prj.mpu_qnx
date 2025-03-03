/*
 * SymmetricBlockCipherCtxImpl.cpp
 *
 *  Created on: Apr 3, 2019
 *      Author: silvi
 */

#include "SymmetricBlockCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "Pkcs7Padding.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
SymmetricBlockCipherCtxImpl::SymmetricBlockCipherCtxImpl(AlgId iAlgId,
                                                         CryptoProvider* cryptoProvider,
                                                         ipc::Connection::Uptr&& conn) noexcept:
    SymmetricBlockCipherCtx(),
    m_DirectTransform(CryptoTransform::kEncrypt),
    m_AlgId(iAlgId),
    m_CryptoService(std::make_unique<CryptoServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_handler(std::make_unique<SymmetricBlockCipherCtxHandler>((std::move(conn)))),
    m_ErrorHandler{std::make_unique<ErrorHandlerBlockCipherCtx>(iAlgId, *m_CryptoService)},
    mProvider{cryptoProvider}
{
    m_CryptoService->getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

bool SymmetricBlockCipherCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService->getServiceData().isKeyAvailable();
}

CryptoService::Uptr SymmetricBlockCipherCtxImpl::GetCryptoService() const noexcept
{
    CryptoService::Uptr aService{std::make_unique<CryptoServiceImpl>(*m_CryptoService)};
    return aService;
}

CryptoPrimitiveId::Uptr SymmetricBlockCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

CryptoProvider& SymmetricBlockCipherCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

core::Result<void> SymmetricBlockCipherCtxImpl::SetKey(const SymmetricKey& key,
                                                       CryptoTransform transform) noexcept
{
    auto errResult = m_ErrorHandler->ValidateSetKey(key, transform);
    if (!errResult)
    {
        return errResult;
    }

    m_DirectTransform = transform;

    ipc::ReqID reqId{ipc::ReqID::AesEcbKeyEncrypt};
    if (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        reqId = ipc::ReqID::AesEcbKeyDecrypt;
    }

    auto result = m_handler->setKey(reqId, key.GetObjectId().mHandleId, transform);
    if (!result)
    {
        return result;
    }

    m_CryptoService->getServiceData().setKeyAvailable(true);
    m_CryptoService->getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<CryptoTransform> SymmetricBlockCipherCtxImpl::GetTransformation() const noexcept
{
    auto errResult = m_ErrorHandler->ValidateGetTransformation();

    if (!errResult)
    {
        return errResult;
    }

    return m_DirectTransform;
}

core::Result<void> SymmetricBlockCipherCtxImpl::Reset() noexcept
{
    return {};
}

core::Result<core::Vector<core::Byte>>
SymmetricBlockCipherCtxImpl::ProcessBlocks(ReadOnlyMemRegion in) const noexcept
{
    auto errResult = m_ErrorHandler->ValidateProcessBlocks(in);
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID reqId{ipc::ReqID::AesEcbEncrypt};
    if (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        reqId = ipc::ReqID::AesEcbDecrypt;
    }

    return m_handler->encryptDecrypt(reqId, in);
}

core::Result<core::Vector<core::Byte>>
SymmetricBlockCipherCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    auto errResult = m_ErrorHandler->ValidateProcessBlock(in, suppressPadding);
    if (!errResult)
    {
        return errResult;
    }

    ipc::ReqID reqId{ipc::ReqID::INVALID_REQ_ID};
    // m_DirectTranform can only have 2 values at this point (kEncrypt or kDecrypt)
    // since it is set on SetKey and the context cannot be used unless initialized with a key
    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        reqId = ipc::ReqID::AesEcbEncrypt;
        if (in.size() < m_CryptoService->GetBlockSize())
        {
            // Block not aligned => add the padding
            // (note: padding should be done based on configured primitive name)

            std::vector<std::uint8_t> paddedIn;
            paddedIn.assign(in.begin(), in.end());

            padding::Pkcs7(m_CryptoService->GetBlockSize()).Pad(paddedIn);

            // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
            return m_handler->encryptDecrypt(reqId, paddedIn);
        }

        // Block aligned => no padding required
        return m_handler->encryptDecrypt(reqId, in);
    }
    else // (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        reqId = ipc::ReqID::AesEcbDecrypt;
        if (in.size() < m_CryptoService->GetBlockSize())
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }

        // For decryption the block is always aligned because of the encryption
        // padding

        auto result = m_handler->encryptDecrypt(reqId, in);
        if (!result)
        {
            return result;
        }

        if (suppressPadding)
        {
            return result;
        }

        return padding::Pkcs7(m_CryptoService->GetBlockSize()).Unpad(*result);
    }
}

} // namespace cryp
} // namespace crypto
} // namespace ara
