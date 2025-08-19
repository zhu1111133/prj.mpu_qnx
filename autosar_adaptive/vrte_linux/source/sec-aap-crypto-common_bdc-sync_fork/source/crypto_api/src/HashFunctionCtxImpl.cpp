/*
 * HashFunctionCtxImpl.cpp
 *
 *  Created on: Jun 7, 2019
 *      Author: silvi
 */

#include "HashFunctionCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "HashFunctionCtxHandler.hpp"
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
    m_DigestService(std::make_shared<DigestServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(CryptoPrimitiveIdImpl{iAlgId})),
    m_handler(std::make_unique<HashFunctionCtxHandler>((std::move(conn)))),
    mProvider(cryptoProvider),
    m_ErrorHandler{std::make_unique<ErrorHandlerHashFunctionCtx>(iAlgId, m_DigestService)}
{
    m_DigestService->SetHandler(m_handler);

    auto digestSize = DigestSizeFromAlgId(iAlgId);
    const auto ivSize = IvSizeFromAlgId(iAlgId);
    m_DigestService->getServiceData().setDigestSize(digestSize);
    m_DigestService->getServiceData().setIvSize(ivSize);
}

//----------Inherited member functions
bool HashFunctionCtxImpl::IsInitialized() const noexcept
{
    return true; // TODO: leave it like this or return based on IsStarted?
}

DigestService::Uptr HashFunctionCtxImpl::GetDigestService() const noexcept
{
    DigestService::Uptr aService{std::make_unique<DigestServiceImpl>(*m_DigestService)};
    return aService;
}

CryptoPrimitiveId::Uptr HashFunctionCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

core::Result<void> HashFunctionCtxImpl::Start(ReadOnlyMemRegion iv) noexcept
{
    auto err = m_ErrorHandler->ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    auto status = m_handler->hashInit(iv, m_AlgId);

    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setUpdated(false);
    m_DigestService->getServiceData().setFinished(false);

    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start() noexcept
{
    ReadOnlyMemRegion emptyIv{nullptr, static_cast<std::size_t>(0)};

    auto err = m_ErrorHandler->ValidateStart();
    if (!err)
    {
        return err;
    }

    auto status = m_handler->hashInit(emptyIv, m_AlgId);

    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setUpdated(false);
    m_DigestService->getServiceData().setFinished(false);

    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Start(const SecretSeed& iv) noexcept
{
    auto err = m_ErrorHandler->ValidateStart(iv);
    if (!err)
    {
        return err;
    }

    m_DigestService->getServiceData().setStarted(true);

    auto status = m_handler->hashInitWithSeed(iv.GetObjectId().mHandleId, m_AlgId);

    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setStarted(false);
        return core::Result<void>::FromError(status.Error());
    }

    m_DigestService->getServiceData().setStarted(true);
    m_DigestService->getServiceData().setUpdated(false);
    m_DigestService->getServiceData().setFinished(false);

    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(const RestrictedUseObject& in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdate();
    if (!err)
    {
        return err;
    }

    auto status = m_handler->hashUpdateWithKey(in.GetObjectId().mHandleId);
    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(ReadOnlyMemRegion in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdate();
    if (!err)
    {
        return err;
    }

    auto status = m_handler->hashUpdate(in);
    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<void> HashFunctionCtxImpl::Update(std::uint8_t in) noexcept
{
    auto err = m_ErrorHandler->ValidateUpdate();
    if (!err)
    {
        return err;
    }

    auto status = m_handler->hashUpdate({&in, 1});
    if (!status.HasValue())
    {
        m_DigestService->getServiceData().setUpdated(false);
        return core::Result<void>::FromError(status.Error());
    }
    m_DigestService->getServiceData().setUpdated(true);
    return core::Result<void>::FromValue();
}

core::Result<core::Vector<core::Byte>> HashFunctionCtxImpl::Finish() noexcept
{
    auto err = m_ErrorHandler->ValidateFinish();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    if (!m_DigestService->getServiceData().isFinished())
    {
        auto status = m_handler->hashFinish();
        if (!status.HasValue())
        {
            m_DigestService->getServiceData().setFinished(false);
            return core::Result<core::Vector<core::Byte>>::FromError(status.Error());
        }
    }
    m_DigestService->getServiceData().setFinished(true);
    return GetDigest();
}

core::Result<core::Vector<core::Byte>>
HashFunctionCtxImpl::GetDigest(std::size_t offset) const noexcept
{
    auto err = m_ErrorHandler->ValidateGetDigest();
    if (!err)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(err.Error());
    }

    auto status = m_handler->hashDigest(offset);
    if (!status.HasValue())
    {
        return core::Result<core::Vector<core::Byte>>::FromError(status.Error());
    }
    return status;
}

CryptoProvider& HashFunctionCtxImpl::MyProvider() const noexcept
{
    return *mProvider;
}

std::uint64_t HashFunctionCtxImpl::GetConnectionID() const noexcept
{
    return m_handler->ConnectionID();
}

} // namespace cryp
} // namespace crypto
} // namespace ara
