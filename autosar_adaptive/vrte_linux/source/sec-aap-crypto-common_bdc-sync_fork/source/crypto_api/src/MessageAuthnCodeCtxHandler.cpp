#include "MessageAuthnCodeCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

MessageAuthnCodeCtxHandler::MessageAuthnCodeCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> MessageAuthnCodeCtxHandler::setIV(const ipc::ReqID iReqID, ReadOnlyMemRegion iv) const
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

core::Result<void> MessageAuthnCodeCtxHandler::update(const ipc::ReqID iReqID, ReadOnlyMemRegion in) const
{
    return setIV(iReqID, in);
}

core::Result<void> MessageAuthnCodeCtxHandler::getSignature(const ipc::ReqID iReqID,
                                                            std::uint32_t& keyId,
                                                            std::size_t& oGuidSize,
                                                            ara::crypto::Guid& generator,
                                                            std::uint64_t& version) const
{
    ipc::IPCRequest req{iReqID};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keyId = mObj->KeyHandleId;
    generator = mObj->Guid_1;
    oGuidSize = mObj->KeySz_1;
    version = mObj->algId;

    return {};
}

core::Result<core::Vector<core::Byte>> MessageAuthnCodeCtxHandler::digest(const ipc::ReqID iReqID) const
{
    ipc::IPCRequest req{iReqID};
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

    return ara::core::Result<core::Vector<core::Byte>>{result};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
