/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "MessageAuthnCodeCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<void> MessageAuthnCodeCtxHandler::setIV(const ipc::ReqID reqID,
                                                     ReadOnlyMemRegion iv) const
{
    if(!iv.empty())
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
    }

    ipc::IPCRequest req{reqID};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> MessageAuthnCodeCtxHandler::update(const ipc::ReqID reqID,
                                                      ReadOnlyMemRegion in) const
{
    return setIV(reqID, in);
}

core::Result<void>
MessageAuthnCodeCtxHandler::getSignature(const ipc::ReqID reqID,
                                         std::size_t& outSize,
                                         CryptoObject ::COIdentifier& outCoid) const
{
    ipc::IPCRequest req{reqID};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    outSize = mObj->KeySz_1;
    outCoid = mObj->Coid;

    return {};
}

core::Result<core::Vector<core::Byte>> MessageAuthnCodeCtxHandler::digest(size_t offset) const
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

// RULECHECKER_comment(1, 5, check_max_parameters, "AUTOSAR defined API, cannot change it", true)
core::Result<bool>
MessageAuthnCodeCtxHandler::Verify(ReadOnlyMemRegion dataIn,
                                   std::size_t truncationLength,
                                   ReadOnlyMemRegion expectedMAC,
                                   core::Optional<ReadOnlyMemRegion> iv) const noexcept
{
    mObj->KeySz_1 = truncationLength;

    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, dataIn, dataIn.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = dataIn.size();

    const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
    copyRes = util::safemem::Copy(shmBuf2, expectedMAC, expectedMAC.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy expectedMAC to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_2 = expectedMAC.size();

    if (iv.has_value())
    {
        mObj->flag_1 = true;

        const core::Span<uint8_t> shmBuf3{mObj->buffType.inOut_3};
        copyRes = util::safemem::Copy(shmBuf3, *iv, iv->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy iv to shm";
            return core::Result<bool>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_3 = iv->size();
    }
    else
    {
        mObj->flag_1 = false;
    }

    const ipc::IPCRequest req{ipc::ReqID::ProcessSingleShotDec};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return {mObj->flag_2};
}

// RULECHECKER_comment(1, 5, check_max_parameters, "AUTOSAR defined API, cannot change it", true)
core::Result<std::size_t>
MessageAuthnCodeCtxHandler::Generate(ReadOnlyMemRegion dataIn,
                                     std::size_t truncationLength,
                                     ReadWriteMemRegion out,
                                     core::Optional<ReadOnlyMemRegion> iv) const noexcept
{
    mObj->KeySz_1 = truncationLength;

    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf1, dataIn, dataIn.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<size_t>::FromError(copyRes.Error());
    }
    mObj->buffType.inOutSz_1 = dataIn.size();

    if (iv.has_value())
    {
        mObj->flag_1 = true;

        const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
        copyRes = util::safemem::Copy(shmBuf2, *iv, iv->size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy iv to shm";
            return core::Result<size_t>::FromError(copyRes.Error());
        }
        mObj->buffType.inOutSz_2 = iv->size();
    }
    else
    {
        mObj->flag_1 = false;
    }

    const ipc::IPCRequest req{ipc::ReqID::ProcessSingleShotEnc};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<size_t>::FromError(err);
    }

    if (mObj->buffType.inOutSz_3 == 0U)
    {
        return 0U;
    }

    copyRes = util::safemem::Copy(out,
                                  core::Span<uint8_t>{mObj->buffType.inOut_3},
                                  mObj->buffType.inOutSz_3);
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
