#include "SymmetricKeyWrapperCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

SymmetricKeyWrapperCtxHandler::SymmetricKeyWrapperCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

ara::core::Result<core::Vector<core::Byte>>
SymmetricKeyWrapperCtxHandler::wrap(const ipc::ReqID iReqID, const std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{iReqID};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return ara::core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    core::Vector<core::Byte> result;
    result.resize(mObj->buffType.inOutSz_2);

    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{mObj->buffType.inOut_2},
                                       mObj->buffType.inOutSz_2);
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy output from shm");
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return result;
}

ara::core::Result<void>
SymmetricKeyWrapperCtxHandler::unwrap(const ipc::ReqID iReqID,
                                      ReadOnlyMemRegion iData,
                                      const std::uint64_t iCryptoAlgId,
                                      const std::uint32_t iAllowedUsageFlags,
                                      std::uint32_t& outId1,
                                      std::uint32_t& outId2,
                                      crypto::Guid& outGenerator,
                                      std::size_t& oKeyActualSz1,
                                      std::size_t& oKeyActualSz2,
                                      std::uint64_t& outVersion) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, iData, iData.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = iData.size();

    mObj->Id_1 = iCryptoAlgId;
    mObj->offset = iAllowedUsageFlags;

    ipc::IPCRequest req{iReqID};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(err);
    }

    outId1 = mObj->KeyHandleId;
    outId2 = mObj->RefKeyHandleId;
    outGenerator = mObj->Guid_1;
    oKeyActualSz1 = mObj->KeySz_1;
    oKeyActualSz2 = mObj->KeySz_2;
    outVersion = mObj->algId;

    return {};
}

ara::core::Result<void>
SymmetricKeyWrapperCtxHandler::unwrap(const ipc::ReqID iReqID,
                                      ReadOnlyMemRegion iData,
                                      const std::uint64_t iCryptoAlgId,
                                      const std::uint32_t iAllowedUsageFlags,
                                      std::uint32_t& outId,
                                      crypto::Guid& outGenerator,
                                      std::size_t& oKeyActualSz1,
                                      std::uint64_t& outVersion) const
{
    std::uint32_t dummyOutId{0U};
    std::size_t dummyKeyActualSz2{0U};
    return unwrap(iReqID,
                  iData,
                  iCryptoAlgId,
                  iAllowedUsageFlags,
                  outId,
                  dummyOutId,
                  outGenerator,
                  oKeyActualSz1,
                  dummyKeyActualSz2,
                  outVersion);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
