/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "KeyDecapsulatorPrivateCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<void>
KeyDecapsulatorPrivateCtxHandler::decapsulateSeed(ReadOnlyMemRegion iData,
                                                  std::size_t& newOutSize,
                                                  CryptoObject::COIdentifier& coid) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = iData.size();

    ipc::IPCRequest req{ipc::ReqID::KEMDecapsulateSeed};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    newOutSize = mObj->KeySz_1;
    coid.mCouid = mObj->Coid.mCouid;
    coid.mHandleId = mObj->KeyHandleId;

    return {};
}

// RULECHECKER_comment(2, 7, check_max_parameters, "Inherited from autosar interface", true);
core::Result<void>
KeyDecapsulatorPrivateCtxHandler::decapsulateKey(ReadOnlyMemRegion input,
                                                 std::uint64_t kdfId,
                                                 std::uint64_t kekAlgId,
                                                 CryptoAlgId keyingDataAlgId,
                                                 AllowedUsageFlags allowedUsage,
                                                 CryptoObject::COIdentifier& coid,
                                                 std::size_t& keySize) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, input, input.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = input.size();

    mObj->Id_1 = kdfId;
    mObj->Id_2 = kekAlgId;
    mObj->Id_4 = keyingDataAlgId;
    mObj->AllowedUsage = allowedUsage;

    ipc::IPCRequest req{ipc::ReqID::KEMDecapsulateKey};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keySize = mObj->KeySz_1;
    coid.mCouid = mObj->Coid.mCouid;
    coid.mHandleId = mObj->KeyHandleId;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
