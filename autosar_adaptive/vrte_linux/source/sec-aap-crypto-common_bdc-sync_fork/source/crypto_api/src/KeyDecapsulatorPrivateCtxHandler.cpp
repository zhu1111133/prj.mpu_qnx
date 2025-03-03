#include "KeyDecapsulatorPrivateCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

KeyDecapsulatorPrivateCtxHandler::KeyDecapsulatorPrivateCtxHandler(
    ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> KeyDecapsulatorPrivateCtxHandler::decapsulateSeed(ReadOnlyMemRegion iData,
                                                                     std::uint32_t& outKeyID,
                                                                     std::size_t& newOutSize,
                                                                     ara::crypto::Guid& generator,
                                                                     std::uint64_t& version) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = iData.size();

    ipc::IPCRequest req{ipc::ReqID::KeyDecapsulateSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    outKeyID = mObj->KeyHandleId;
    newOutSize = mObj->KeySz_1;
    generator = mObj->Guid_1;
    version = mObj->algId;

    return {};
}

core::Result<void>
KeyDecapsulatorPrivateCtxHandler::decapsulateKey(ReadOnlyMemRegion input,
                                                 std::uint64_t kdfId,
                                                 std::uint64_t kekAlgId,
                                                 CryptoAlgId keyingDataAlgId,
                                                 AllowedUsageFlags allowedUsage,
                                                 std::uint32_t& keyId,
                                                 ara::crypto::Guid& keyGeneratorId,
                                                 std::uint64_t& keyVersion,
                                                 std::size_t& keySize) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, input, input.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = input.size();

    mObj->Id_1 = kdfId;
    mObj->Id_2 = kekAlgId;
    mObj->Id_4 = keyingDataAlgId;
    mObj->AllowedUsage = allowedUsage;

    ipc::IPCRequest req{ipc::ReqID::KeyDecapsulateKey};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keyId = mObj->KeyHandleId;
    keySize = mObj->KeySz_1;
    keyGeneratorId = mObj->Guid_1;
    keyVersion = mObj->algId;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
