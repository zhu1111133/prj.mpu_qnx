/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "HashFunctionCtxHandler.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "SafeMemFunctions.hpp"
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

core::Result<void> HashFunctionCtxHandler::Start(ReadOnlyMemRegion iv) const
{
    mObj->buffType.inOutSz_1 = iv.size();
    if (iv.size() != 0)
    {
        memcpy(mObj->buffType.inOut_1.data(), iv.data(), iv.size());
    }

    IPCRequest req{ReqID::Start};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::StartWithSeed(std::uint32_t inId) const
{
    mObj->KeyHandleId = inId;

    IPCRequest req{ReqID::StartWithSeed};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::UpdateWithKey(std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    IPCRequest req{ReqID::UpdateWithRestrictedObj};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::Update(ReadOnlyMemRegion in) const
{
    mObj->buffType.inOutSz_1 = in.size();
    memcpy(mObj->buffType.inOut_1.data(), in.data(), in.size());

    IPCRequest req{ReqID::Update};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<void> HashFunctionCtxHandler::Finish() const
{
    IPCRequest req{ReqID::Finish};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(err);
    }

    return {};
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxHandler::GetDigest(std::size_t offset) const
{
    core::Vector<core::Byte> result;

    IPCRequest req{ReqID::GetDigest};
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

core::Result<std::size_t> HashFunctionCtxHandler::GetDigest(ReadWriteMemRegion output,
                                                            std::size_t offset) const
{
    ipc::IPCRequest req{ipc::ReqID::GetDigest};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<std::size_t>::FromError(err);
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= mObj->buffType.inOutSz_2)
    {
        return {{}};
    }

    const size_t outputSize{mObj->buffType.inOutSz_2 - offset};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto src = core::Span<uint8_t>{mObj->buffType.inOut_2}.subspan(offset);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(output, src, outputSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return outputSize;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
