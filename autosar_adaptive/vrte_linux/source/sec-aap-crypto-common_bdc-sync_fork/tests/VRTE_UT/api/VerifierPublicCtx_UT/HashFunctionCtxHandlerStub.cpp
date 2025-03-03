#include "HashFunctionCtxHandler.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "crypto_error_domain.h"
#include <cstring>

namespace ara
{
namespace crypto
{
namespace cryp
{
using namespace api::utils;
using namespace ipc;

HashFunctionCtxHandler::HashFunctionCtxHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<void> HashFunctionCtxHandler::hashInit(ReadOnlyMemRegion iv, CryptoAlgId shaAlg) const
{
    mObj->algId = shaAlg;
    mObj->buffType.inOutSz_1 = iv.size();
    if (iv.size() != 0)
    {
        memcpy(mObj->buffType.inOut_1.data(), iv.data(), iv.size());
    }

    IPCRequest req{ReqID::HashInit};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashInitWithSeed(std::uint32_t inId, CryptoAlgId shaAlg) const
{
    mObj->KeyHandleId = inId;
    mObj->algId = shaAlg;

    IPCRequest req{ReqID::HashInitWithSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashUpdateWithKey(std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    IPCRequest req{ReqID::HashUpdateWithKey};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashUpdate(ReadOnlyMemRegion in) const
{
    mObj->buffType.inOutSz_1 = in.size();
    memcpy(mObj->buffType.inOut_1.data(), in.data(), in.size());

    IPCRequest req{ReqID::HashUpdate};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::hashFinish() const
{
    IPCRequest req{ReqID::HashFinish};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxHandler::hashDigest(std::size_t offset) const
{
    core::Vector<core::Byte> result;

    IPCRequest req{ReqID::HashDigest};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err);
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= mObj->buffType.inOutSz_2)
    {
        return {result};
    }

    const size_t resultSize = mObj->buffType.inOutSz_2 - offset;
    result.resize(resultSize);
    memcpy(result.data(), mObj->buffType.inOut_2.data() + offset, resultSize);

    return {result};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
