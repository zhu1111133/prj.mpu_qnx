#include "KeyEncapsulatorPublicCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

KeyEncapsulatorPublicCtxHandler::KeyEncapsulatorPublicCtxHandler(
    ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<core::Vector<core::Byte>>
KeyEncapsulatorPublicCtxHandler::encapsulate(std::size_t keySize,
                                             std::uint64_t kdfId,
                                             std::uint64_t kekAlgId) const
{
    mObj->KeySz_1 = keySize;
    mObj->Id_1 = kdfId;
    mObj->Id_2 = kekAlgId;

    ipc::IPCRequest req{ipc::ReqID::KeyEncapsulateWrapMaterial};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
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

core::Result<void> KeyEncapsulatorPublicCtxHandler::addKeyingData(const std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{ipc::ReqID::KeyEncapsulateAddKeyingData};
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
