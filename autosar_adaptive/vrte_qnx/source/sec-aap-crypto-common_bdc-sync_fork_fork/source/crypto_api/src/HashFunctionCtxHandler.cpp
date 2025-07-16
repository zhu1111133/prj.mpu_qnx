/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "HashFunctionCtxHandler.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<void> HashFunctionCtxHandler::Start(ReadOnlyMemRegion iv) const
{
    // IV can be empty since not all algs need IVs
    if (!iv.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto copyRes = util::safemem::Copy(shmBuf, iv, iv.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy input to shm";
            return core::Result<void>::FromError(copyRes.Error());
        }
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

core::Result<void> HashFunctionCtxHandler::StartWithSeed(std::uint32_t inId) const
{
    mObj->KeyHandleId = inId;

    ipc::IPCRequest req{ipc::ReqID::StartWithSeed};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::UpdateWithKey(std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{ipc::ReqID::UpdateWithRestrictedObj};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::Update(ReadOnlyMemRegion in) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, in, in.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = in.size();

    ipc::IPCRequest req{ipc::ReqID::Update};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::Finish() const
{
    ipc::IPCRequest req{ipc::ReqID::Finish};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxHandler::GetDigest(std::size_t offset) const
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

core::Result<std::size_t> HashFunctionCtxHandler::GetDigest(ReadWriteMemRegion output,
                                                            std::size_t offset) const
{
    ipc::IPCRequest req{ipc::ReqID::GetDigest};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<std::size_t>::FromError(err);
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= mObj->buffType.inOutSz_2)
    {
        return {{}};
    }

    const size_t outputSize{mObj->buffType.inOutSz_2 - offset};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto src = core::Span<uint8_t>{mObj->buffType.inOut_2}.subspan(offset);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(output, src, outputSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return outputSize;
}

// RULECHECKER_comment(1, 4, check_max_parameters, "cannot reduce parameters", true)
core::Result<std::size_t> HashFunctionCtxHandler::Hash(ReadOnlyMemRegion dataIn,
                                                       std::size_t truncationLength,
                                                       ReadWriteMemRegion dataOut,
                                                       core::Optional<ReadOnlyMemRegion> iv) const
{
    auto copyRes = util::safemem::Copy(mObj->buffType.inOut_1, dataIn, dataIn.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<std::size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = dataIn.size();

    mObj->KeySz_1 = truncationLength;

    if (iv.has_value())
    {
        copyRes = util::safemem::Copy(mObj->buffType.inOut_2, *iv, iv->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy input to shm";
            return core::Result<std::size_t>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_2 = iv->size();
        mObj->flag_1 = true;
    }
    else
    {
        mObj->flag_1 = true;
    }

    constexpr ipc::IPCRequest req{ipc::ReqID::ProcessSingleShot};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to send data";
        return core::Result<std::size_t>::FromError(err);
    }

    if (mObj->buffType.inOutSz_3 == 0U)
    {
        return 0U;
    }

    copyRes = util::safemem::Copy(dataOut, mObj->buffType.inOut_3, mObj->buffType.inOutSz_3);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }

    return {mObj->buffType.inOutSz_3};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
