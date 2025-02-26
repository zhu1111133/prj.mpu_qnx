/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "StreamCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectAllocator.hpp"
#include "Pkcs7Padding.hpp"
#include "StreamCipherCtxHandler.hpp"
#include "base_id_types.h"
#include "crypto_object_uid.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
StreamCipherCtxImpl::StreamCipherCtxImpl(AlgId iAlgId,
                                         CryptoProvider* cryptoProvider,
                                         ipc::Connection::Uptr&& conn) noexcept:
    StreamCipherCtx(),
    m_DirectTransform(CryptoTransform::kEncrypt),
    m_AlgId(iAlgId),
    m_BlockService{iAlgId},
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    m_ErrorHandler{iAlgId, m_BlockService},
    mProvider(cryptoProvider)
{
}

bool StreamCipherCtxImpl::IsInitialized() const noexcept
{
    return m_BlockService.IsKeyAvailable();
}

CryptoPrimitiveId::Uptr StreamCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(m_AlgId)};
    return aPrimitive;
}

BlockService::Uptr StreamCipherCtxImpl::GetBlockService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<BlockServiceImpl>(m_AlgId);

    service->getServiceData().setKeyAvailable(m_BlockService.IsKeyAvailable());
    service->getServiceData().setStarted(m_BlockService.getServiceData().isStarted());
    service->getServiceData().setFinished(m_BlockService.getServiceData().isFinished());
    service->SetProcessBytesCalled(m_BlockService.ProcessBytesCalled());
    service->UpdateCurrentSeekOffset(m_BlockService.CurrentSeekOffset(), true);
    service->getServiceData().setAllowedFlags(m_BlockService.GetAllowedUsage());
    service->getServiceData().setActualKeyCOUID(m_BlockService.GetActualKeyCOUID());

    return service;
}

bool StreamCipherCtxImpl::IsBytewiseMode() const noexcept
{
    return m_BlockService.IsBytewiseMode;
}

bool StreamCipherCtxImpl::IsSeekableMode() const noexcept
{
    return m_BlockService.IsSeekableMode;
}

core::Result<void> StreamCipherCtxImpl::Seek(const std::int64_t offset, bool fromBegin) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateSeek(offset, fromBegin);
    if (!res)
    {
        return res;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = m_handler.Seek(offset, fromBegin);
    if (!result)
    {
        return result;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto update = m_BlockService.UpdateCurrentSeekOffset(offset, fromBegin);

    return update;
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::ProcessBlocks(ReadOnlyMemRegion in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateProcessBlocks(in);
    if (!res)
    {
        return res;
    }
    return m_handler.ProcessBlocks(in);
}

core::Result<void> StreamCipherCtxImpl::ProcessBlocks(ReadWriteMemRegion inOut) noexcept
{
    static_cast<void>(inOut); // static_cast added to avoid SCA warnings (unused_parameter)

    return core::Result<void>::FromError(CryptoErrc::kUnsupported);
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::ProcessBytes(ReadOnlyMemRegion in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateProcessBytes(in);
    if (!res)
    {
        return res;
    }

    m_BlockService.SetProcessBytesCalled(true);

    // add bytes to cache
    static_cast<void>(mBytesCache.insert(mBytesCache.cend(), in.cbegin(), in.cend()));

    // do nothing if we don't have a full block
    if (mBytesCache.size() < m_BlockService.GetBlockSize())
    {
        return {{}};
    }

    // get num of bytes that are left over
    const size_t leftoverBytes{mBytesCache.size() % m_BlockService.GetBlockSize()};

    // get blocks which will be sent to backend for processing
    in = ReadOnlyMemRegion{mBytesCache.data(), mBytesCache.size() - leftoverBytes};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = m_handler.ProcessBlocks(in);
    if (!result)
    {
        return result;
    }

    // update bytes cache
    if (leftoverBytes != 0U)
    {
        static_cast<void>(std::move(mBytesCache.end() - static_cast<long>(leftoverBytes),
                                    mBytesCache.end(),
                                    mBytesCache.begin()));
    }

    mBytesCache.resize(leftoverBytes);

    return result;
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::finishWithoutPadding(ReadOnlyMemRegion in)
{
    static_cast<void>(in); // static_cast added to avoid SCA warnings (unused_parameter)

    // do nothing if we don't have any bytes
    if (mBytesCache.empty())
    {
        return {{}};
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = m_handler.ProcessBlocks(mBytesCache, true);
    if (!result)
    {
        return result;
    }

    mBytesCache.clear();

    return result;
}

core::Result<core::Vector<core::Byte>> StreamCipherCtxImpl::finishWithPadding(ReadOnlyMemRegion in)
{
    static_cast<void>(in); // static_cast added to avoid SCA warnings (unused_parameter)

    if (m_DirectTransform == CryptoTransform::kEncrypt)
    {
        // add padding; assume PCKS7 for now
        padding::Pkcs7 pkcs{m_BlockService.GetBlockSize()};
        pkcs.Pad(mBytesCache);
    }
    else
    {
        // do nothing for decrypt when no bytes are available
        if (mBytesCache.empty())
        {
            return {{}};
        }

        if ((mBytesCache.size() % m_BlockService.GetBlockSize()) != 0U)
        {
            LOG_ERROR << "cache not aligned to block";
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }

    // clang-format off
    // RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto result = m_handler.ProcessBlocks(mBytesCache, true);
    if (!result)
    {
        return result;
    }

    mBytesCache.clear();

    if (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        // remove padding; assume PCKS7 for now
        padding::Pkcs7 pkcs{m_BlockService.GetBlockSize()};
        return pkcs.Unpad(*result);
    }

    return result;
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::FinishBytes(ReadOnlyMemRegion in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateFinishBytes(in);
    if (!res)
    {
        return res;
    }

    m_BlockService.getServiceData().setFinished(true);

    // add bytes to cache
    static_cast<void>(mBytesCache.insert(mBytesCache.cend(), in.cbegin(), in.cend()));

    if (m_BlockService.HasPadding)
    {
        return finishWithPadding(in);
    }

    return finishWithoutPadding(in);
}

std::size_t StreamCipherCtxImpl::CountBytesInCache() const noexcept
{
    return mBytesCache.size();
}

core::Result<void> StreamCipherCtxImpl::SetKey(const SymmetricKey& key,
                                               CryptoTransform transform) noexcept
{
    mIsUsageViolationError = false;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateSetKey(key, transform);
    if (!res)
    {
        if(res.CheckError(CryptoErrorDomain::Errc::kUsageViolation))
        {
            mIsUsageViolationError = true;
        }
        return res;
    }

    m_DirectTransform = transform;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setKeyRes = m_handler.setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId, transform);
    if (!setKeyRes)
    {
        LOG_ERROR << "SetKey failed:" << setKeyRes.Error().Message();
        return setKeyRes;
    }

    m_BlockService.getServiceData().setKeyAvailable(true);
    m_BlockService.getServiceData().setAllowedFlags(key.GetAllowedUsage());
    m_BlockService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<CryptoTransform> StreamCipherCtxImpl::GetTransformation() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateGetTransformation();
    if (!res)
    {
        return res;
    }
    return m_DirectTransform;
}

core::Result<void> StreamCipherCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateStart(iv);
    if (!res)
    {
        return res;
    }

    res = m_handler.Start(iv);
    if (!res)
    {
        return res;
    }

    m_BlockService.getServiceData().setStarted(true);
    m_BlockService.ResetCurrentSeekOffset();
    m_BlockService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> StreamCipherCtxImpl::Start(const SecretSeed& iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = m_ErrorHandler.ValidateStart(iv);
    if (!res)
    {
        return res;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto setSeedRes = m_handler.setSeed(ipc::ReqID::StartWithSeed, iv.GetObjectId().mHandleId);
    if (!setSeedRes)
    {
        LOG_ERROR << "SetSeed failed:" << setSeedRes.Error().Message();
        return setSeedRes;
    }

    m_BlockService.getServiceData().setStarted(true);
    m_BlockService.ResetCurrentSeekOffset();
    m_BlockService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> StreamCipherCtxImpl::Reset() noexcept
{
    m_BlockService.getServiceData().setKeyAvailable(false);
    m_BlockService.getServiceData().setStarted(false);
    m_BlockService.getServiceData().setFinished(false);
    m_BlockService.ResetCurrentSeekOffset();
    m_BlockService.SetProcessBytesCalled(false);
    mBytesCache.clear();

    return {};
}

CryptoProvider& StreamCipherCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

core::Result<std::size_t>
StreamCipherCtxImpl::ProcessSingleShot(ReadOnlyMemRegion dataIn,
                                       ReadWriteMemRegion dataOut,
                                       core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    const auto err = m_ErrorHandler.ValidateSingleShot(dataIn, iv, mIsUsageViolationError);
    if (!err)
    {
        return core::Result<std::size_t>::FromError(err.Error());
    }

    auto ret = m_handler.ProcessSingleShot(dataIn, dataOut, *iv);
    if (!ret)
    {
        LOG_ERROR << "single shot failed:" << ret.Error().Message();
        return core::Result<size_t>::FromError(ret.Error());
    }

    m_BlockService.getServiceData().setFinished(true);

    return ret;
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* StreamCipherCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void StreamCipherCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
