#include "HashFunctionCtxHandler.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

HashFunctionCtxHandler::HashFunctionCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> HashFunctionCtxHandler::hashInit(ReadOnlyMemRegion iv, CryptoAlgId shaAlg) const
{
    // IV can be empty since not all algs need IVs
    if (!iv.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        auto copyRes = util::safemem::Copy(shmBuf, iv, iv.size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy input to shm");
            return core::Result<void>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_1 = iv.size();

    mObj->algId = shaAlg;

    ipc::IPCRequest req{ipc::ReqID::HashInit};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashInitWithSeed(std::uint32_t inId, CryptoAlgId shaAlg) const
{
    mObj->KeyHandleId = inId;
    mObj->algId = shaAlg;

    ipc::IPCRequest req{ipc::ReqID::HashInitWithSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashUpdateWithKey(std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{ipc::ReqID::HashUpdateWithKey};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashUpdate(ReadOnlyMemRegion in) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = in.size();

    ipc::IPCRequest req{ipc::ReqID::HashUpdate};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashFinish() const
{
    ipc::IPCRequest req{ipc::ReqID::HashFinish};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxHandler::hashDigest(std::size_t offset) const
{
    ipc::IPCRequest req{ipc::ReqID::HashDigest};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= mObj->buffType.inOutSz_2)
    {
        return {{}};
    }

    const size_t resultSize = mObj->buffType.inOutSz_2 - offset;

    core::Vector<core::Byte> result;
    result.resize(resultSize);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_2.data() + offset,
                                                           mObj->buffType.inOut_2.size() - offset},
                                       resultSize);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy output from shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
