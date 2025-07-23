/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "SymmetricBlockCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoLog.hpp"
#include "ObjectAllocator.hpp"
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
    m_CryptoService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_CryptoService},
    mProvider{cryptoProvider}
{
    m_CryptoService.getServiceData().setBlockSize(api::utils::AES_BLOCK_SIZE_16);
}

bool SymmetricBlockCipherCtxImpl::IsInitialized() const noexcept
{
    return m_CryptoService.getServiceData().isKeyAvailable();
}

CryptoService::Uptr SymmetricBlockCipherCtxImpl::GetCryptoService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<CryptoServiceImpl>(m_AlgId);
    service->getServiceData().setBlockSize(m_CryptoService.GetBlockSize());
    service->getServiceData().setKeyAvailable(m_CryptoService.IsKeyAvailable());
    service->getServiceData().setActualKeyCOUID(m_CryptoService.GetActualKeyCOUID());

    return service;
}

CryptoPrimitiveId::Uptr SymmetricBlockCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

CryptoProvider& SymmetricBlockCipherCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

core::Result<void> SymmetricBlockCipherCtxImpl::SetKey(const SymmetricKey& key,
                                                       CryptoTransform transform) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!errResult)
    {
        return errResult;
    }

    m_DirectTransform = transform;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId, transform);
    if (!result)
    {
        LOG_ERROR << "SetKey failed:" << result.Error().Message();
        return result;
    }

    m_CryptoService.getServiceData().setKeyAvailable(true);
    m_CryptoService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<CryptoTransform> SymmetricBlockCipherCtxImpl::GetTransformation() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateGetTransformation();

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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateProcessBlocks(in);
    if (!errResult)
    {
        return errResult;
    }
    return m_handler.ProcessBlocks(in);
}

core::Result<core::Vector<core::Byte>>
SymmetricBlockCipherCtxImpl::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto errResult = m_ErrorHandler.ValidateProcessBlock(in, suppressPadding);
    if (!errResult)
    {
        return errResult;
    }

    // m_DirectTranform can only have 2 values at this point (kEncrypt or kDecrypt)
    // since it is set on SetKey and the context cannot be used unless initialized with a key
    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        if (in.size() < m_CryptoService.GetBlockSize())
        {
            // Block not aligned => add the padding
            // (note: padding should be done based on configured primitive name)

            PmrVector<std::uint8_t> paddedIn{GlobalMemoryPool::get().get_memory_resource()};
			//SEM: Changed from vector::assign to vector::insert to avoid compiler warning (error) w.r.t. null argument 1
            //paddedIn.assign(in.begin(), in.end());
            paddedIn.insert(paddedIn.end(), in.begin(), in.end());

            padding::Pkcs7 pkcs{m_CryptoService.GetBlockSize()};
            pkcs.Pad(paddedIn);

            // clang-format off
            // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
            return m_handler.ProcessBlocks(paddedIn);
            // clang-format on
        }

        // Block aligned => no padding required
        return m_handler.ProcessBlocks(in);
    }
    else // (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        if (in.size() < m_CryptoService.GetBlockSize())
        {
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }

        // For decryption the block is always aligned because of the encryption
        // padding

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto result = m_handler.ProcessBlocks(in);
        if (!result)
        {
            return result;
        }

        if (suppressPadding)
        {
            return result;
        }

        padding::Pkcs7 pkcs{m_CryptoService.GetBlockSize()};
        return pkcs.Unpad(*result);
    }
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* SymmetricBlockCipherCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void SymmetricBlockCipherCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
