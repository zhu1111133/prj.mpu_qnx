#include "RandomGeneratorCtxHandler.hpp"

#include "AlgId.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

RandomGeneratorCtxHandler::RandomGeneratorCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> RandomGeneratorCtxHandler::rngInit() const
{
    ipc::IPCRequest req{ipc::ReqID::RngInit};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }
    return {};
}

core::Result<void> RandomGeneratorCtxHandler::rngFree() const
{
    ipc::IPCRequest req{ipc::ReqID::RngFree};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }
    return {};
}

bool RandomGeneratorCtxHandler::sendReadOnlyMemRegion(ipc::ReqID reqId, ReadOnlyMemRegion buffer) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, buffer, buffer.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return false;
    }

    mObj->buffType.inOutSz_1 = buffer.size();

    ipc::IPCRequest req{reqId};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        CLOG_ERROR("retcode nok: reqId=%s, %s", ReqID_toString(req.reqId), err.Message().data());
        return false;
    }
    return true;
}

core::Result<core::Vector<core::Byte>> RandomGeneratorCtxHandler::rngGenerate(std::uint32_t count,
                                                                              CryptoAlgId iAlgId) const
{
    mObj->algId = iAlgId;
    mObj->offset = count;

    ipc::IPCRequest req{ipc::ReqID::RngGenerate};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        // (SWS_CRYPT_00507) For Global RNG return  kBusyResource
        // (SWS_CRYPT_00508) For Local RNG return kUninitializedContext
        if(iAlgId == CtxAlgId::RNG_GLOBAL)
        {
            err = CryptoErrc::kBusyResource;
        }

        else
        {
            err = CryptoErrc::kUninitializedContext;
        }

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

bool RandomGeneratorCtxHandler::isGlobalRngInit() const
{
    ipc::IPCRequest req{ipc::ReqID::RngGlobalInit};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return false;
    }
    return true;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
