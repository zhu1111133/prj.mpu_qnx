/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "SignerPrivateCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<void>
SignerPrivateCtxHandler::SignPreHashedWithHashCtx(std::uint64_t hashFuncId,
                                                  CryptoObject::COIdentifier& coid,
                                                  std::size_t& signatureSize) const
{
    mObj->Id_1 = hashFuncId;

    ipc::IPCRequest req{ipc::ReqID::SignPreHashedWithHashCtx};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    coid = mObj->Coid;
    signatureSize = mObj->KeySz_1;

    return {};
}

core::Result<void>
SignerPrivateCtxHandler::SignPreHashedWithHashValue(ReadOnlyMemRegion value,
                                                    CryptoObject::COIdentifier& coid,
                                                    std::size_t& signatureSize) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, value, value.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = value.size();

    ipc::IPCRequest req{ipc::ReqID::SignPreHashedWithHashValue};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    coid = mObj->Coid;
    signatureSize = mObj->KeySz_1;

    return {};
}

core::Result<core::Vector<core::Byte>> SignerPrivateCtxHandler::Sign(ReadOnlyMemRegion value) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, value, value.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = value.size();

    ipc::IPCRequest req{ipc::ReqID::Sign};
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

    return {result};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
