/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "DigestServiceImpl.hpp"
#include "HashFunctionCtxHandler.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "MockDigestService.hpp"
#include "ObjectAllocator.hpp"
#include "SecretSeedImpl.hpp"
#include "SignatureImpl.hpp"
#include "cryobj/signature.h"
#include "mem_region.h"

using namespace api::utils;

namespace ara
{
namespace crypto
{
namespace cryp
{
using namespace ipc;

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
}

//----------Inherited member functions
bool HashFunctionCtxImpl::IsInitialized() const noexcept
{
    return true;
}

DigestService::Uptr HashFunctionCtxImpl::GetDigestService() const noexcept
{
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
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start() noexcept
{
    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start(const SecretSeed& iv) noexcept
{
    m_DigestService.getServiceData().setStarted(true);
    m_DigestService.getServiceData().setUpdated(false);
    m_DigestService.getServiceData().setFinished(false);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(const RestrictedUseObject& in) noexcept
{
    m_DigestService.getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(ReadOnlyMemRegion in) noexcept
{
    m_DigestService.getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(std::uint8_t in) noexcept
{
    m_DigestService.getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxImpl::Finish() noexcept
{
    m_DigestService.getServiceData().setFinished(true);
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
    }

    m_DigestService.getServiceData().setFinished(true);

    return GetDigest(output);
}

core::Result<core::Vector<core::Byte>>
HashFunctionCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    return core::Result<core::Vector<core::Byte>>::FromValue({});
}

core::Result<std::size_t> HashFunctionCtxImpl::GetDigest(ReadWriteMemRegion output,
                                                         std::size_t offset) const noexcept
{
    const auto err = m_ErrorHandler.ValidateGetDigest();
    if (!err)
    {
        return core::Result<std::size_t>::FromError(err.Error());
    }

    return m_handler.GetDigest(output, offset);
}

CryptoProvider& HashFunctionCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

std::uint64_t HashFunctionCtxImpl::GetConnectionID() const noexcept
{
    return 0;
}

void* HashFunctionCtxImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoContext(count);
}

void HashFunctionCtxImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeCryptoContext(ptr);
}

ara::core::Result<std::size_t>
HashFunctionCtxImpl::Hash(ReadOnlyMemRegion data,
                          std::size_t offset,
                          ReadWriteMemRegion out,
                          core::Optional<ReadOnlyMemRegion> iv) noexcept
{
    return core::Result<std::size_t>::FromValue();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
