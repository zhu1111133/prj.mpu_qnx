/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "AuthCipherCtxHandler.hpp"

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<core::Vector<core::Byte>> AuthCipherCtxHandler::Encrypt(ReadOnlyMemRegion in) const
{
    return processRequest(ipc::ReqID::Encrypt, in, core::Optional<ReadOnlyMemRegion>{});
}

core::Result<void> AuthCipherCtxHandler::Encrypt(ReadWriteMemRegion inOut) const
{
    return processRequest(ipc::ReqID::Encrypt, inOut, core::Optional<ReadOnlyMemRegion>{});
}

core::Result<core::Vector<core::Byte>>
AuthCipherCtxHandler::Decrypt(ReadOnlyMemRegion in, ReadOnlyMemRegion expectedTag) const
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

core::Result<core::Vector<core::Byte>> AuthCipherCtxHandler::GetDigest(size_t offset) const
{
    const ipc::IPCRequest req{ipc::ReqID::GetDigest};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    // coverity[autosar_cpp14_a4_7_1_violation] cannot wrap
    const size_t resultSize{mObj->buffType.inOutSz_2 - offset};

    core::Vector<core::Byte> result{};
    result.resize(resultSize);

    const auto src = core::Span<uint8_t>{mObj->buffType.inOut_2}.subspan(offset);

    const auto copyRes = util::safemem::Copy(result, src, resultSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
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

core::Result<void> AuthCipherCtxHandler::handleRequest(const ipc::ReqID reqId,
                                                       ReadOnlyMemRegion in) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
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
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = in.size();

    if (expectedTag.has_value())
    {
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *expectedTag, expectedTag->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy tag to shm";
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

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_2);

    copyRes = util::safemem::Copy(result,
                                  core::Span<uint8_t>{mObj->buffType.inOut_2},
                                  mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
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
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = inOut.size();

    if (expectedTag.has_value())
    {
        LOG_INFO << "expected tag has value";
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *expectedTag, expectedTag->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy tag to shm";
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
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    return {};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
core::Result<size_t> AuthCipherCtxHandler::ProcessSingleShotDec(ReadOnlyMemRegion in,
                                                                ReadWriteMemRegion out,
                                                                ReadOnlyMemRegion associatedData,
                                                                ReadWriteMemRegion tag,
                                                                ReadOnlyMemRegion iV) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = in.size();

    if (!associatedData.empty())
    {
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, associatedData, associatedData.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy associated data to shm";
            return core::Result<size_t>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_2 = associatedData.size();

    const core::Span<uint8_t> shmBuf3{mObj->buffType.inOut_3};
    copyRes = util::safemem::Copy(shmBuf3, iV, iV.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy iV to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_3 = iV.size();

    const core::Span<uint8_t> shmBuf4{mObj->buffType.inOut_4};
    copyRes = util::safemem::Copy(shmBuf4, tag, tag.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy tag to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_4 = tag.size();

    const ipc::IPCRequest req{ipc::ReqID::ProcessSingleShotDec};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<size_t>::FromError(err);
    }

    copyRes = util::safemem::Copy(out,
                                  core::Span<uint8_t>{mObj->buffType.inOut_1},
                                  mObj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }

    return {mObj->buffType.inOutSz_1};
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
core::Result<size_t> AuthCipherCtxHandler::ProcessSingleShotEnc(ReadOnlyMemRegion in,
                                                                ReadWriteMemRegion out,
                                                                ReadOnlyMemRegion associatedData,
                                                                ReadWriteMemRegion tag,
                                                                ReadOnlyMemRegion iV) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = in.size();

    if (!associatedData.empty())
    {
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, associatedData, associatedData.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy data to shm";
            return core::Result<size_t>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_2 = associatedData.size();

    const core::Span<uint8_t> shmBuf3{mObj->buffType.inOut_3};
    copyRes = util::safemem::Copy(shmBuf3, iV, iV.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy iV to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_3 = iV.size();
    mObj->buffType.inOutSz_4 = tag.size();

    const ipc::IPCRequest req{ipc::ReqID::ProcessSingleShotEnc};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<size_t>::FromError(err);
    }

    copyRes = util::safemem::Copy(out,
                                  core::Span<uint8_t>{mObj->buffType.inOut_1},
                                  mObj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }

    copyRes = util::safemem::Copy(tag,
                                  core::Span<uint8_t>{mObj->buffType.inOut_4},
                                  mObj->buffType.inOutSz_4);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy tag from shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }

    return {mObj->buffType.inOutSz_1};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
