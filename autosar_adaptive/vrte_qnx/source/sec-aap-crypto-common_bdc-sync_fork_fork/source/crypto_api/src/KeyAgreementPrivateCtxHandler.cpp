/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "KeyAgreementPrivateCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
// RULECHECKER_comment(1, 4, check_max_parameters, "Inherited from autosar interface", true);
core::Result<void> KeyAgreementPrivateCtxHandler::AgreeSeed(CryptoAlgId algId,
                                                            std::uint32_t publicKeyId,
                                                            AllowedUsageFlags seedAllowedUsage,
                                                            std::uint32_t& seedId) const
{
    mObj->algId = algId;
    mObj->RefKeyHandleId = publicKeyId;
    mObj->AllowedUsage = seedAllowedUsage;

    ipc::IPCRequest req{ipc::ReqID::AgreeSeed};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    seedId = mObj->KeyHandleId;

    return {};
}

// RULECHECKER_comment(2, 7, check_max_parameters, "Inherited from autosar interface", true);
core::Result<void>
KeyAgreementPrivateCtxHandler::AgreeKeyWithKdf(CryptoAlgId targetAlgId,
                                               CryptoAlgId kdfAlgId,
                                               AllowedUsageFlags allowedUsage,
                                               ReadOnlyMemRegion salt,
                                               std::uint32_t otherKeyId,
                                               std::uint64_t kdfId,
                                               CryptoObject::COIdentifier& coid) const
{
    // salt can be empty
    if (!salt.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy input to shm";
            return core::Result<void>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_1 = salt.size();

    mObj->Id_1 = targetAlgId;
    mObj->Id_2 = kdfAlgId;
    mObj->AllowedUsage = allowedUsage;
    mObj->RefKeyHandleId = otherKeyId;
    mObj->Id_4 = kdfId;

    ipc::IPCRequest req{ipc::ReqID::AgreeKeyWithKdf};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    coid = mObj->Coid;

    return {};
}

// RULECHECKER_comment(1, 5, check_max_parameters, "Inherited from autosar interface", true);
core::Result<void> KeyAgreementPrivateCtxHandler::AgreeKey(CryptoAlgId targetAlgId,
                                                           AllowedUsageFlags allowedUsage,
                                                           ReadOnlyMemRegion salt,
                                                           std::uint32_t otherKeyId,
                                                           CryptoObject::COIdentifier& coid) const
{
    // salt can be empty
    if (!salt.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
        if (!copyRes)
        {
            LOG_ERROR << "failed to copy input to shm";
            return core::Result<void>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_1 = salt.size();

    mObj->Id_1 = targetAlgId;
    mObj->AllowedUsage = allowedUsage;
    mObj->RefKeyHandleId = otherKeyId;

    ipc::IPCRequest req{ipc::ReqID::AgreeKey};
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
