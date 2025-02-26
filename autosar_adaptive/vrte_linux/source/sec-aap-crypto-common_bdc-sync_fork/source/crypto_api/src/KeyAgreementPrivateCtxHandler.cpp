#include "KeyAgreementPrivateCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

KeyAgreementPrivateCtxHandler::KeyAgreementPrivateCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> KeyAgreementPrivateCtxHandler::AgreeSeed(CryptoAlgId algId,
                                                            std::uint32_t publicKeyId,
                                                            AllowedUsageFlags seedAllowedUsage,
                                                            std::uint32_t& seedId) const
{
    mObj->algId = algId;
    mObj->RefKeyHandleId = publicKeyId;
    mObj->AllowedUsage = seedAllowedUsage;

    ipc::IPCRequest req{ipc::ReqID::AgreeSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    seedId = mObj->KeyHandleId;

    return {};
}

core::Result<void> KeyAgreementPrivateCtxHandler::AgreeKeyWithKdf(std::uint64_t algId,
                                                                  std::uint64_t targetAlgId,
                                                                  std::uint64_t kdfAlgId,
                                                                  AllowedUsageFlags allowedUsage,
                                                                  ReadOnlyMemRegion salt,
                                                                  std::uint32_t otherKeyId,
                                                                  std::uint64_t kdfId,
                                                                  std::uint32_t& keyId,
                                                                  ara::crypto::Guid& generator,
                                                                  std::uint64_t& version) const
{
    // salt can be empty
    if (!salt.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy input to shm");
            return core::Result<void>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_1 = salt.size();

    mObj->algId = algId;
    mObj->Id_1 = targetAlgId;
    mObj->Id_2 = kdfAlgId;
    mObj->AllowedUsage = allowedUsage;
    mObj->RefKeyHandleId = otherKeyId;
    mObj->Id_4 = kdfId;

    ipc::IPCRequest req{ipc::ReqID::AgreeKeyWithKdf};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keyId = mObj->KeyHandleId;
    generator = mObj->Guid_1;
    version = mObj->Id_4;

    return {};
}

core::Result<void> KeyAgreementPrivateCtxHandler::AgreeKey(std::uint64_t algId,
                                                           std::uint64_t targetAlgId,
                                                           AllowedUsageFlags allowedUsage,
                                                           ReadOnlyMemRegion salt,
                                                           std::uint32_t otherKeyId,
                                                           std::uint32_t& keyId,
                                                           ara::crypto::Guid& generator,
                                                           std::uint64_t& version) const
{
    // salt can be empty
    if (!salt.empty())
    {
        const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
        auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
        if (!copyRes)
        {
            CLOG_ERROR("failed to copy input to shm");
            return core::Result<void>::FromError(copyRes.Error());
        }
    }
    mObj->buffType.inOutSz_1 = salt.size();

    mObj->algId = algId;
    mObj->Id_1 = targetAlgId;
    mObj->AllowedUsage = allowedUsage;
    mObj->RefKeyHandleId = otherKeyId;

    ipc::IPCRequest req{ipc::ReqID::AgreeKey};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keyId = mObj->KeyHandleId;
    generator = mObj->Guid_1;
    version = mObj->Id_4;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
