#include "StreamCipherCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

StreamCipherCtxHandler::StreamCipherCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void>
StreamCipherCtxHandler::seek(const ipc::ReqID iReqID, std::int64_t offset, bool fromBegin) const

{
    mObj->i64_1 = offset;
    mObj->flag_1 = fromBegin;

    ipc::IPCRequest req{iReqID};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>>
StreamCipherCtxHandler::encryptDecrypt(const ipc::ReqID iReqID, ReadOnlyMemRegion in) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = in.size();

    ipc::IPCRequest req{iReqID};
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

core::Result<void> StreamCipherCtxHandler::setIV(const ipc::ReqID iReqID, ReadOnlyMemRegion iv) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, iv, iv.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = iv.size();

    ipc::IPCRequest req{iReqID};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
