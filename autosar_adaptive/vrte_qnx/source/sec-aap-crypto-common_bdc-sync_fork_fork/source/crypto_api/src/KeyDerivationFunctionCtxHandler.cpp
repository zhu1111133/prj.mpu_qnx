/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "KeyDerivationFunctionCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
// clang-format off
// RULECHECKER_comment(2, 11, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
core::Result<void> KeyDerivationFunctionCtxHandler::init(CryptoAlgId targetAlgId,
                                                         std::size_t targetKeySize,
                                                         AllowedUsageFlags targetAllowedUsage,
                                                         ReadOnlyMemRegion ctxLabel) const
{
    mObj->Id_1 = targetAlgId;
    mObj->KeySz_1 = targetKeySize;
    mObj->AllowedUsage = targetAllowedUsage;

    mObj->buffType.inOutSz_1 = ctxLabel.size();

    if (!ctxLabel.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto copyRes = util::safemem::Copy(shmBuf, ctxLabel, ctxLabel.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy ctxLabel to shm";
            return core::Result<void>::FromError(copyRes.Error());
        }
    }

    ipc::IPCRequest req{ipc::ReqID::KDFInit};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::addSalt(ReadOnlyMemRegion salt) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = salt.size();

    ipc::IPCRequest req{ipc::ReqID::KDFAddSalt};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void>
KeyDerivationFunctionCtxHandler::addSecretSalt(const std::uint32_t saltGuid) const
{
    mObj->KeyHandleId = saltGuid;

    ipc::IPCRequest req{ipc::ReqID::KDFAddSecretSalt};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::configIterations(std::uint32_t iterations) const
{
    mObj->iterations = iterations;

    ipc::IPCRequest req{ipc::ReqID::KDFConfigIterations};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::setSourceKeyMaterial(std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{ipc::ReqID::KDFSetSourceKeyMaterial};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::derive(CryptoObject::COIdentifier& coid,
                                                           bool isSession,
                                                           bool isExportable) const
{

    mObj->flag_1 = isSession;
    mObj->flag_2 = isExportable;

    ipc::IPCRequest req{ipc::ReqID::KDFDerive};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    coid = mObj->Coid;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
