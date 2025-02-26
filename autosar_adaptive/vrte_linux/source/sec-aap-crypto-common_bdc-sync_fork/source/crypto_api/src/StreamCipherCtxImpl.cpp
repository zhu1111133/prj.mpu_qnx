/*
 * StreamCipherCtxImpl.cpp
 *
 *  Created on: Apr 23, 2019
 *      Author: silvi
 */

#include "StreamCipherCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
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
    m_handler(std::make_unique<StreamCipherCtxHandler>((std::move(conn)))),
    m_ErrorHandler(std::make_unique<ErrorHandlerStreamCipher>(iAlgId, m_BlockService)),
    mProvider(cryptoProvider)
{
}

bool StreamCipherCtxImpl::IsInitialized() const noexcept
{
    return m_BlockService.IsKeyAvailable();
}

CryptoPrimitiveId::Uptr StreamCipherCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId)};
    return aPrimitive;
}

BlockService::Uptr StreamCipherCtxImpl::GetBlockService() const noexcept
{
    BlockService::Uptr aService{std::make_unique<BlockServiceImpl>(m_BlockService)};
    return aService;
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
    auto res = m_ErrorHandler->ValidateSeek(offset, fromBegin);
    if (!res)
    {
        return res;
    }

    auto result = m_handler->seek(ipc::ReqID::AesCtrSeek, offset, fromBegin);
    if (!result)
    {
        return result;
    }

    m_BlockService.UpdateCurrentSeekOffset(offset);

    return {};
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::ProcessBlocks(ReadOnlyMemRegion in) noexcept
{
    auto res = m_ErrorHandler->ValidateProcessBlocks(in);
    if (!res)
    {
        return res;
    }
    return process(in);
}

core::Result<void> StreamCipherCtxImpl::ProcessBlocks(ReadWriteMemRegion inOut) noexcept
{
    static_cast<void>(inOut); // static_cast added to avoid SCA warnings (unused_parameter)

    return core::Result<void>::FromError(CryptoErrc::kUnsupported);
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::ProcessBytes(ReadOnlyMemRegion in) noexcept
{
    auto res = m_ErrorHandler->ValidateProcessBytes(in);
    if (!res)
    {
        return res;
    }

    m_BlockService.SetProcessBytesCalled(true);

    // add bytes to cache
    static_cast<void>(mBytesCache.insert(mBytesCache.end(), in.begin(), in.end()));

    // do nothing if we don't have a full block
    if (mBytesCache.size() < m_BlockService.GetBlockSize())
    {
        return {{}};
    }

    // get num of bytes that are left over
    const auto leftoverBytes = mBytesCache.size() % m_BlockService.GetBlockSize();

    // get blocks which will be sent to backend for processing
    in = ReadOnlyMemRegion{mBytesCache.data(), mBytesCache.size() - leftoverBytes};

    auto result = process(in);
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

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto result = process(mBytesCache);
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
        padding::Pkcs7(m_BlockService.GetBlockSize()).Pad(mBytesCache);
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
            CLOG_ERROR("cache not aligned to block");
            return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kInvalidInputSize);
        }
    }

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    auto result = process(mBytesCache);
    if (!result)
    {
        return result;
    }

    mBytesCache.clear();

    if (m_DirectTransform == CryptoTransform::kDecrypt)
    {
        // remove padding; assume PCKS7 for now
        return padding::Pkcs7(m_BlockService.GetBlockSize()).Unpad(*result);
    }

    return result;
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxImpl::FinishBytes(ReadOnlyMemRegion in) noexcept
{
    auto res = m_ErrorHandler->ValidateFinishBytes(in);
    if (!res)
    {
        return res;
    }

    m_BlockService.getServiceData().setFinished(true);

    // add bytes to cache
    static_cast<void>(mBytesCache.insert(mBytesCache.end(), in.begin(), in.end()));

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
    auto res = m_ErrorHandler->ValidateSetKey(key, transform);
    if (!res)
    {
        return res;
    }

    m_DirectTransform = transform;

    ipc::ReqID reqId{ipc::ReqID::INVALID_REQ_ID};

    if ((m_AlgId == CtxAlgId::CBC_AES_128_PKCS7) || (m_AlgId == CtxAlgId::CBC_AES_192_PKCS7) ||
        (m_AlgId == CtxAlgId::CBC_AES_256_PKCS7))
    {
        if (m_DirectTransform == CryptoTransform::kEncrypt)
        {
            reqId = ipc::ReqID::AesCbcKeyEncrypt;
        }

        if (m_DirectTransform == CryptoTransform::kDecrypt)
        {
            reqId = ipc::ReqID::AesCbcKeyDecrypt;
        }
    }
    if ((m_AlgId == CtxAlgId::CTR_AES_128) || (m_AlgId == CtxAlgId::CTR_AES_256) ||
        (m_AlgId == CtxAlgId::CTR_AES_192))
    {
        if (m_DirectTransform == CryptoTransform::kEncrypt)
        {
            reqId = ipc::ReqID::AesCtrKeyEncrypt;
        }

        if (m_DirectTransform == CryptoTransform::kDecrypt)
        {
            reqId = ipc::ReqID::AesCtrKeyDecrypt;
        }
    }

    auto setKeyRes = m_handler->setKey(reqId, key.GetObjectId().mHandleId, transform);
    auto keyAvailable = setKeyRes.HasValue();
    if (!keyAvailable)
    {
        CLOG_ERROR("SetKey failed: %s", setKeyRes.Error().Message().data());
        return setKeyRes;
    }

    m_BlockService.getServiceData().setKeyAvailable(keyAvailable);
    m_BlockService.getServiceData().setAllowedFlags(key.GetAllowedUsage());
    m_BlockService.getServiceData().setActualKeyCOUID(key.GetObjectId().mCouid);

    return {};
}

core::Result<CryptoTransform> StreamCipherCtxImpl::GetTransformation() const noexcept
{
    auto res = m_ErrorHandler->ValidateGetTransformation();
    if (!res)
    {
        return res;
    }
    return m_DirectTransform;
}

core::Result<void> StreamCipherCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    auto res = m_ErrorHandler->ValidateStart(iv);
    if (!res)
    {
        return res;
    }

    ipc::ReqID aReq{ipc::ReqID::AesCbcKeyEncrypt};

    switch (m_AlgId)
    {
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
    {
        aReq = ipc::ReqID::AesCbcSetIV;
        break;
    }
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::CTR_AES_256:
    {
        aReq = ipc::ReqID::AesCtrSetIV;
        break;
    }
    }

    res = m_handler->setIV(aReq, iv);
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
    auto res = m_ErrorHandler->ValidateStart(iv);
    if (!res)
    {
        return res;
    }

    ipc::ReqID aReq{ipc::ReqID::AesCbcKeyEncrypt};

    switch (m_AlgId)
    {
    case CtxAlgId::CBC_AES_128_PKCS7:
    case CtxAlgId::CBC_AES_192_PKCS7:
    case CtxAlgId::CBC_AES_256_PKCS7:
    {
        aReq = ipc::ReqID::AesCbcSetSeedIV;
        break;
    }
    case CtxAlgId::CTR_AES_128:
    case CtxAlgId::CTR_AES_192:
    case CtxAlgId::CTR_AES_256:
    {
        aReq = ipc::ReqID::AesCtrSetSeedIV;
        break;
    }
    }

    auto setSeedRes = m_handler->setSeed(aReq, iv.GetObjectId().mHandleId);
    if (!setSeedRes)
    {
        CLOG_ERROR("SetSeed failed: %s", setSeedRes.Error().Message().data());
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

core::Result<core::Vector<core::Byte>> StreamCipherCtxImpl::process(ReadOnlyMemRegion in) const
{
    ipc::ReqID reqId{ipc::ReqID::INVALID_REQ_ID};

    if ((m_AlgId == CtxAlgId::CBC_AES_128_PKCS7) || (m_AlgId == CtxAlgId::CBC_AES_192_PKCS7) ||
        (m_AlgId == CtxAlgId::CBC_AES_256_PKCS7))

    {
        if (m_DirectTransform == CryptoTransform::kEncrypt)
        {
            reqId = ipc::ReqID::AesCbcEncrypt;
        }

        if (m_DirectTransform == CryptoTransform::kDecrypt)
        {
            reqId = ipc::ReqID::AesCbcDecrypt;
        }
    }
    else if ((m_AlgId == CtxAlgId::CTR_AES_128) || (m_AlgId == CtxAlgId::CTR_AES_256) ||
             (m_AlgId == CtxAlgId::CTR_AES_192))
    {
        if (m_DirectTransform == CryptoTransform::kEncrypt)
        {
            reqId = ipc::ReqID::AesCtrEncrypt;
        }

        if (m_DirectTransform == CryptoTransform::kDecrypt)
        {
            reqId = ipc::ReqID::AesCtrDecrypt;
        }
    }
    else
    {
        CLOG_ERROR("kUnexpectedValue: algId not supported: %lu", m_AlgId);
        return core::Result<core::Vector<core::Byte>>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kUnexpectedValue, 0));
    }

    return m_handler->encryptDecrypt(reqId, in);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
