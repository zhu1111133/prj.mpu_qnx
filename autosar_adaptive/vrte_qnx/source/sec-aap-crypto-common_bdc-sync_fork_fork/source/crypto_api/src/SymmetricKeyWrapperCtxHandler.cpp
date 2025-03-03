/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "SymmetricKeyWrapperCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
ara::core::Result<core::Vector<core::Byte>>
SymmetricKeyWrapperCtxHandler::Wrap(const std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    const ipc::IPCRequest req{ipc::ReqID::KeyWrap};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return ara::core::Result<core::Vector<core::Byte>>::FromError(err);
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

// RULECHECKER_comment(2, 5, check_max_parameters, "Inherited from autosar interface", true);
ara::core::Result<void>
SymmetricKeyWrapperCtxHandler::UnwrapSeed(const ReadOnlyMemRegion data,
                                          const std::uint64_t algId,
                                          const std::uint32_t allowedUsageFlags,
                                          CryptoObject::COIdentifier& seedCoid,
                                          std::size_t& seedSize) const
{
    return unwrap(ipc::ReqID::KeyUnwrapSeed, data, algId, allowedUsageFlags, seedCoid, seedSize);
}

// RULECHECKER_comment(2, 5, check_max_parameters, "Inherited from autosar interface", true);
ara::core::Result<void>
SymmetricKeyWrapperCtxHandler::UnwrapKey(const ReadOnlyMemRegion data,
                                         const std::uint64_t algId,
                                         const std::uint32_t allowedUsageFlags,
                                         CryptoObject::COIdentifier& keyCoid,
                                         std::size_t& keySize) const
{
    return unwrap(ipc::ReqID::KeyUnwrap, data, algId, allowedUsageFlags, keyCoid, keySize);
}

// RULECHECKER_comment(1, 6, check_max_parameters, "Inherited from autosar interface", true);
ara::core::Result<void> SymmetricKeyWrapperCtxHandler::unwrap(const ipc::ReqID reqID,
                                                              const ReadOnlyMemRegion data,
                                                              const std::uint64_t algId,
                                                              const std::uint32_t allowedUsageFlags,
                                                              CryptoObject::COIdentifier& keyCoid,
                                                              std::size_t& keySize) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, data, data.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = data.size();

    mObj->Id_1 = algId;
    mObj->offset = allowedUsageFlags;

    const ipc::IPCRequest req{reqID};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(err);
    }

    keyCoid.mCouid = mObj->Coid.mCouid;

    keyCoid.mHandleId = mObj->KeyHandleId;
    keySize = mObj->KeySz_1;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
