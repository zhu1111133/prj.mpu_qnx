/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "VerifierPublicCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<bool> VerifierPublicCtxHandler::Verify(ReadOnlyMemRegion value,
                                                    ReadOnlyMemRegion signature,
                                                    ReadOnlyMemRegion context) const
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf1, value, value.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy value to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = value.size();

    const core::Span<uint8_t> shmBuf2{mObj->buffType.inOut_2};
    copyRes = util::safemem::Copy(shmBuf2, signature, signature.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy signature to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_2 = signature.size();

    // context is not used

    ipc::IPCRequest req{ipc::ReqID::Verify};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

core::Result<bool>
VerifierPublicCtxHandler::VerifyPreHashedWithHashCtxAndSigObj(std::uint64_t hashCtxId,
                                                              std::uint32_t signatureId,
                                                              ReadOnlyMemRegion context) const
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    mObj->Id_1 = hashCtxId;
    mObj->KeyHandleId = signatureId;
    // context is not used

    ipc::IPCRequest req{ipc::ReqID::VerifyPreHashedWithHashCtxAndSigObj};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

core::Result<bool>
VerifierPublicCtxHandler::VerifyPreHashedWithHashValAndSigObj(CryptoAlgId hashAlgId,
                                                              ReadOnlyMemRegion hashValue,
                                                              std::uint32_t signatureId) const
{
    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf1, hashValue, hashValue.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy value to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = hashValue.size();

    mObj->algId = hashAlgId;
    mObj->KeyHandleId = signatureId;
    // context is not used

    ipc::IPCRequest req{ipc::ReqID::VerifyPreHashedWithHashValAndSigObj};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

core::Result<bool>
VerifierPublicCtxHandler::VerifyPreHashedWithHashCtxAndSigVal(std::uint64_t hashCtxId,
                                                              ReadOnlyMemRegion signature,
                                                              ReadOnlyMemRegion context) const
{
    static_cast<void>(context); // static_cast added to avoid SCA warnings (unused_parameter)

    const core::Span<uint8_t> shmBuf1{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf1, signature, signature.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy signature to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = signature.size();

    mObj->Id_1 = hashCtxId;
    // context is not used

    ipc::IPCRequest req{ipc::ReqID::VerifyPreHashedWithHashCtxAndSigVal};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
