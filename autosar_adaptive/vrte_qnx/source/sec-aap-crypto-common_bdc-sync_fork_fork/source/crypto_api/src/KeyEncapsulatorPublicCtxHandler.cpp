/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "KeyEncapsulatorPublicCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

core::Result<core::Vector<core::Byte>>
KeyEncapsulatorPublicCtxHandler::encapsulate(std::uint64_t kdfId, CryptoAlgId kekAlgId) const
{
    mObj->Id_1 = kdfId;
    mObj->Id_2 = kekAlgId;

    ipc::IPCRequest req{ipc::ReqID::KEMEncapsulate};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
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

core::Result<void> KeyEncapsulatorPublicCtxHandler::addKeyingData(const std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{ipc::ReqID::KEMAddKeyingData};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
