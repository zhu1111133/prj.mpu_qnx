/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#include "HashFunctionCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "HashFunctionCtxHandler.hpp"
#include "ObjectAllocator.hpp"
#include "SecretSeedImpl.hpp"
#include "cryobj/signature.h"
#include "mem_region.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
HashFunctionCtxImpl::HashFunctionCtxImpl(AlgId iAlgId,
                                         CryptoProvider* cryptoProvider,
                                         ipc::Connection::Uptr&& conn) noexcept:
    HashFunctionCtx(),
    m_AlgId(iAlgId),
    m_PrimitiveId{iAlgId},
    m_handler{std::move(conn)},
    mProvider(cryptoProvider),
    m_DigestService{iAlgId, m_handler},
    m_ErrorHandler{iAlgId, m_DigestService}
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto digestSize = DigestSizeFromAlgId(iAlgId);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto ivSize = IvSizeFromAlgId(iAlgId);
    m_DigestService.getServiceData().setDigestSize(digestSize);
    m_DigestService.getServiceData().setIvSize(ivSize);
}

//----------Inherited member functions
bool HashFunctionCtxImpl::IsInitialized() const noexcept
{
    return true; // TODO: leave it like this or return based on IsStarted?
}

DigestService::Uptr HashFunctionCtxImpl::GetDigestService() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto service = std::make_unique<DigestServiceImpl>(m_AlgId, m_handler);
    service->getServiceData().setDigestSize(m_DigestService.GetDigestSize());
    service->getServiceData().setIvSize(m_DigestService.GetIvSize());
    service->getServiceData().setStarted(m_DigestService.IsStarted());
    service->getServiceData().setUpdated(m_DigestService.getServiceData().isUpdated());
    service->getServiceData().setFinished(m_DigestService.IsFinished());

    return service;
}

CryptoPrimitiveId::Uptr HashFunctionCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{
        std::make_unique<CryptoPrimitiveIdImpl>(m_PrimitiveId.GetPrimitiveId())};
    return aPrimitive;
}

core::Result<void> HashFunctionCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.Start(iv);

    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> HashFunctionCtxImpl::Start() noexcept
{
    ReadOnlyMemRegion emptyIv{nullptr, static_cast<std::size_t>(0)};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateStart();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.Start(emptyIv);

    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> HashFunctionCtxImpl::Start(const SecretSeed& iv) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    m_DigestService.getServiceData().setStarted(true);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.StartWithSeed(iv.GetObjectId().mHandleId);
    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);

    return {};
}

core::Result<void> HashFunctionCtxImpl::Update(const RestrictedUseObject& in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdate();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.UpdateWithKey(in.GetObjectId().mHandleId);
    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }
    m_DigestService.getServiceData().setUpdated(true);

    return {};
}

core::Result<void> HashFunctionCtxImpl::Update(ReadOnlyMemRegion in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdate();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.Update(in);
    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }
    m_DigestService.getServiceData().setUpdated(true);

    return {};
}

core::Result<void> HashFunctionCtxImpl::Update(std::uint8_t in) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = m_ErrorHandler.ValidateUpdate();
    if (!err)
    {
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto status = m_handler.Update({&in, 1});
    if (!status.HasValue())
    {
        m_DigestService.getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService.getServiceData().setUpdated(true);

    return {};
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxImpl::Finish() noexcept
{
    const auto err = m_ErrorHandler.ValidateFinish();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    if (!m_DigestService.getServiceData().isFinished())
    {
        auto status = m_handler.Finish();
        if (!status.HasValue())
        {
            m_DigestService.getServiceData().setFinished(false);
            return core::Result<core::Vector<core::Byte>>::FromError(status.Error());
        }
        m_DigestService.getServiceData().setFinished(true);
    }

    return GetDigest();
}

core::Result<std::size_t> HashFunctionCtxImpl::Finish(ReadWriteMemRegion output) noexcept
{
    const auto err = m_ErrorHandler.ValidateFinish();
    if (!err)
    {
        return core::Result<std::size_t>::FromError(err.Error());
    }

    if (!m_DigestService.getServiceData().isFinished())
    {
        auto status = m_handler.Finish();
        if (!status.HasValue())
        {
            m_DigestService.getServiceData().setFinished(false);
            return core::Result<std::size_t>::FromError(status.Error());
        }
        m_DigestService.getServiceData().setFinished(true);
    }

    return GetDigest(output);
}

core::Result<core::Vector<core::Byte>>
HashFunctionCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    const auto err = m_ErrorHandler.ValidateGetDigest();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= m_DigestService.GetDigestSize())
    {
        return {{}};
    }

    return m_handler.GetDigest(offset);
}

core::Result<std::size_t> HashFunctionCtxImpl::GetDigest(ReadWriteMemRegion output,
                                                         std::size_t offset) const noexcept
{
    const auto err = m_ErrorHandler.ValidateGetDigest();
    if (!err)
    {
        return core::Result<std::size_t>::FromError(err.Error());
    }

    // [SWS_CRYPT_21116] If (full_digest_size <= offset) then return_size = 0 bytes
    if (offset >= m_DigestService.GetDigestSize())
    {
        return {{}};
    }

    return m_handler.GetDigest(output, offset);
}

CryptoProvider& HashFunctionCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

std::uint64_t HashFunctionCtxImpl::GetConnectionID() const noexcept
{
    return m_handler.ConnectionID();
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
ara::core::Result<std::size_t>
HashFunctionCtxImpl::Hash(ReadOnlyMemRegion dataIn,
                          std::size_t truncationLength,
                          ReadWriteMemRegion dataOut,
                          core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    auto res = m_ErrorHandler.ValidateHash(truncationLength, dataOut, iv);
    if (!res)
    {
        return res;
    }
    return m_handler.Hash(dataIn, truncationLength, dataOut, iv);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* HashFunctionCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void HashFunctionCtxImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeCryptoContext(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
