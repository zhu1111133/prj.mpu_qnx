#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "DigestServiceImpl.hpp"
#include "HashFunctionCtxHandler.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "MockDigestService.hpp"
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
    m_AlgId(iAlgId),
    m_DigestService(new DigestServiceImpl(iAlgId)),
    m_PrimitiveId(new CryptoPrimitiveIdImpl{iAlgId}),
    m_handler(new HashFunctionCtxHandler{std::move(conn)}),
    mProvider(cryptoProvider),
    m_ErrorHandler{nullptr}
{
}

//----------Inherited member functions
bool HashFunctionCtxImpl::IsInitialized() const noexcept
{
    return true;
}

DigestService::Uptr HashFunctionCtxImpl::GetDigestService() const noexcept
{
    // auto* mock = hash_func_globals::GetDigestServiceMock();
    // DigestService::Uptr aService{mock};
    DigestService::Uptr aService{new DigestServiceImpl(*m_DigestService)};
    return aService;
}

CryptoPrimitiveId::Uptr HashFunctionCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{new CryptoPrimitiveIdImpl(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<void> HashFunctionCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start() noexcept
{
    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setUpdated(false);
    m_DigestService->getServiceData().setFinished(false);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start(const SecretSeed& iv) noexcept
{
    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setUpdated(false);
    m_DigestService->getServiceData().setFinished(false);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(const RestrictedUseObject& in) noexcept
{
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(ReadOnlyMemRegion in) noexcept
{
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(std::uint8_t in) noexcept
{
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxImpl::Finish() noexcept
{
    m_DigestService->getServiceData().setFinished(true);
    return GetDigest();
}

core::Result<core::Vector<core::Byte>>
HashFunctionCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    return core::Result<core::Vector<core::Byte>>::FromValue({});
}

CryptoProvider& HashFunctionCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

std::uint64_t HashFunctionCtxImpl::GetConnectionID() const noexcept
{
    return 0;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
