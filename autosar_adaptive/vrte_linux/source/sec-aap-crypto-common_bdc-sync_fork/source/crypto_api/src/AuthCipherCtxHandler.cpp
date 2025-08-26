#include "AuthCipherCtxHandler.hpp"

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

AuthCipherCtxHandler::AuthCipherCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<core::Vector<core::Byte>> AuthCipherCtxHandler::Encrypt(ReadOnlyMemRegion in) const
{
    return processRequest(ipc::ReqID::Encrypt, in, core::Optional<ReadOnlyMemRegion>{});
}

core::Result<void> AuthCipherCtxHandler::Encrypt(ReadWriteMemRegion inOut) const
{
    return processRequest(ipc::ReqID::Encrypt, inOut, core::Optional<ReadOnlyMemRegion>{});
}

core::Result<core::Vector<core::Byte>> AuthCipherCtxHandler::Decrypt(ReadOnlyMemRegion in,
                                                                     ReadOnlyMemRegion expectedTag) const
{
    return processRequest(ipc::ReqID::Decrypt, in, core::Optional<ReadOnlyMemRegion>{expectedTag});
}

core::Result<void> AuthCipherCtxHandler::Decrypt(ReadWriteMemRegion inOut,
                                                 ReadOnlyMemRegion expectedTag) const
{
    return processRequest(ipc::ReqID::Decrypt,
                          inOut,
                          core::Optional<ReadOnlyMemRegion>{expectedTag});
}

core::Result<core::Vector<core::Byte>> AuthCipherCtxHandler::GetDigest() const
{
    ipc::IPCRequest req{ipc::ReqID::GetDigest};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result;
    result.resize(mObj->buffType.inOutSz_2);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_2},
                                       mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy output from shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

core::Result<void> AuthCipherCtxHandler::Start(ReadOnlyMemRegion iv) const
{
    return handleRequest(ipc::ReqID::Start, iv);
}

core::Result<void> AuthCipherCtxHandler::Update(ReadOnlyMemRegion in) const
{
    return handleRequest(ipc::ReqID::Update, in);
}

core::Result<void> AuthCipherCtxHandler::Update(uint8_t in) const
{
    const std::array<uint8_t, 1> inBuf{{in}};
    return handleRequest(ipc::ReqID::Update, ReadOnlyMemRegion{inBuf.data(), inBuf.size()});
}

core::Result<void> AuthCipherCtxHandler::handleRequest(const ipc::ReqID reqId, ReadOnlyMemRegion in) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = in.size();

    ipc::IPCRequest req{reqId};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxHandler::processRequest(ipc::ReqID reqId,
                                     ReadOnlyMemRegion in,
                                     core::Optional<ReadOnlyMemRegion> expectedTag) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, in, in.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = in.size();

    if (expectedTag.has_value())
    {
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *expectedTag, expectedTag->size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy tag to shm");
            return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_2 = expectedTag->size();
    }

    ipc::IPCRequest req{reqId};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result;
    result.resize(mObj->buffType.inOutSz_2);

    copyRes = util::safemem::Copy(result,
                                  core::Span<uint8_t>{mObj->buffType.inOut_2},
                                  mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy output from shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

core::Result<void>
AuthCipherCtxHandler::processRequest(ipc::ReqID reqId,
                                     ReadWriteMemRegion inOut,
                                     core::Optional<ReadOnlyMemRegion> expectedTag) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, inOut, inOut.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = inOut.size();

    if (expectedTag.has_value())
    {
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *expectedTag, expectedTag->size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy tag to shm");
            return core::Result<void>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_2 = expectedTag->size();
    }

    ipc::IPCRequest req{reqId};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    copyRes = util::safemem::Copy(inOut,
                                  core::Span<uint8_t>{mObj->buffType.inOut_2},
                                  mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy output from shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
