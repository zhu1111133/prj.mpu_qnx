/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "SigEncodePrivateCtxHandler.hpp"

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<core::Vector<core::Byte>>
SigEncodePrivateCtxHandler::sigEncode(ReadOnlyMemRegion in) const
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

    ipc::IPCRequest req{ipc::ReqID::SigEncodePrivate};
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

} // namespace cryp
} // namespace crypto
} // namespace ara
