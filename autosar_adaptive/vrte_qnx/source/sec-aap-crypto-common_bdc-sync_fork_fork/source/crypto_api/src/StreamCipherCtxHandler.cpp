/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "StreamCipherCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<void> StreamCipherCtxHandler::Seek(std::int64_t offset, bool fromBegin) const

{
    mObj->i64_1 = offset;
    mObj->flag_1 = fromBegin;

    const ipc::IPCRequest req{ipc::ReqID::Seek};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>> StreamCipherCtxHandler::ProcessBlocks(ReadOnlyMemRegion in,
                                                                             bool isFinish) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = in.size();

    ipc::IPCRequest req{isFinish ? ipc::ReqID::Finish : ipc::ReqID::ProcessBlocks};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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

core::Result<void> StreamCipherCtxHandler::Start(ReadOnlyMemRegion iv) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, iv, iv.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = iv.size();

    ipc::IPCRequest req{ipc::ReqID::Start};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<std::size_t>
StreamCipherCtxHandler::ProcessSingleShot(ReadOnlyMemRegion in,
                                          ReadWriteMemRegion out,
                                          core::Optional<ReadOnlyMemRegion> iV) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = in.size();

    if (iV.has_value())
    {
        mObj->flag_1 = true;
        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *iV, iV->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy iV to shm";
            return core::Result<size_t>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_2 = iV->size();
    }
    else
    {
        mObj->flag_1 = false;
    }

    const ipc::IPCRequest req{ipc::ReqID::ProcessSingleShot};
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

} // namespace cryp
} // namespace crypto
} // namespace ara
