#include "KeyDerivationFunctionCtxHandler.hpp"

#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{

KeyDerivationFunctionCtxHandler::KeyDerivationFunctionCtxHandler(
    ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> KeyDerivationFunctionCtxHandler::init(CryptoAlgId algId, std::size_t keySize) const
{
    mObj->Id_1 = algId;
    mObj->KeySz_1 = keySize;

    ipc::IPCRequest req{ipc::ReqID::KDFInit};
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
    auto copyRes = util::safemem::Copy(shmBuf, salt, salt.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<void>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = salt.size();

    ipc::IPCRequest req{ipc::ReqID::KDFAddSalt};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::addSecretSalt(const std::uint32_t saltGuid) const
{
    mObj->KeyHandleId = saltGuid;

    ipc::IPCRequest req{ipc::ReqID::KDFAddSecretSalt};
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
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> KeyDerivationFunctionCtxHandler::derive(std::uint32_t& keyId,
                                                           ara::crypto::Guid& generator,
                                                           std::uint64_t& version) const
{
    ipc::IPCRequest req{ipc::ReqID::KDFDerive};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    keyId = mObj->KeyHandleId;
    generator = mObj->Guid_1;
    version = mObj->algId;

    return {};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
