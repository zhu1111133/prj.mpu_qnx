/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "RandomGeneratorCtxHandler.hpp"

#include "AlgId.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<void> RandomGeneratorCtxHandler::rngInit() const
{
    ipc::IPCRequest req{ipc::ReqID::RngInit};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }
    return {};
}

bool RandomGeneratorCtxHandler::sendReadOnlyMemRegion(ipc::ReqID reqId,
                                                      ReadOnlyMemRegion buffer) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, buffer, buffer.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return false;
    }

    mObj->buffType.inOutSz_1 = buffer.size();

    ipc::IPCRequest req{reqId};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "retcode nok: reqId " << ReqID_toString(req.reqId) << err.Message();
        return false;
    }
    return true;
}

core::Result<core::Vector<core::Byte>>
RandomGeneratorCtxHandler::rngGenerate(std::uint32_t count, CryptoAlgId iAlgId) const
{
    mObj->algId = iAlgId;
    mObj->offset = count;

    ipc::IPCRequest req{ipc::ReqID::RngGenerate};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        // (SWS_CRYPT_00507) For Global RNG return  kBusyResource
        // (SWS_CRYPT_00508) For Local RNG return kUninitializedContext
        if (iAlgId == CtxAlgId::RNG_GLOBAL)
        {
            err = CryptoErrc::kBusyResource;
        }

        else
        {
            err = CryptoErrc::kUninitializedContext;
        }

        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result{};
    result.resize(mObj->buffType.inOutSz_2);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_2},
                                       mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

bool RandomGeneratorCtxHandler::isGlobalRngInit() const
{
    ipc::IPCRequest req{ipc::ReqID::RngGlobalInit};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
