#include "RandomGeneratorCtxImpl.hpp"

#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "ExtensionServiceImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
RandomGeneratorCtxImpl::RandomGeneratorCtxImpl(AlgId iAlgId,
                                               CryptoProvider* cryptoProvider,
                                               ipc::Connection::Uptr&& conn) noexcept:
    RandomGeneratorCtx(),
    m_IsInitialized(false),
    m_handler(std::make_unique<RandomGeneratorCtxHandler>((std::move(conn)))),
    m_ExtensionService(std::make_unique<ExtensionServiceImpl>(iAlgId)),
    m_PrimitiveId(std::make_unique<CryptoPrimitiveIdImpl>(iAlgId)),
    m_Provider{cryptoProvider}
{
    // Init only local rng
    if (iAlgId == CtxAlgId::RNG_LOCAL)
    {
        auto err = m_handler->rngInit();
        if (!err)
        {
            CLOG_ERROR("rngInit failed: %s", err.Error().Message().data());
        }
        else
        {
            m_IsInitialized = true;
        }
    }
    else if (iAlgId == CtxAlgId::RNG_GLOBAL)
    {
        m_IsInitialized = m_handler->isGlobalRngInit();
    }
}

RandomGeneratorCtxImpl::~RandomGeneratorCtxImpl() noexcept
{
    auto err = m_handler->rngFree();
    if (!err)
    {
        CLOG_ERROR("rngFree failed: %s", err.Error().Message().data());
    }
}

bool RandomGeneratorCtxImpl::IsInitialized() const noexcept
{
    return m_IsInitialized;
}

ExtensionService::Uptr RandomGeneratorCtxImpl::GetExtensionService() const noexcept
{
    ExtensionService::Uptr aService{std::make_unique<ExtensionServiceImpl>(*m_ExtensionService)};
    return aService;
}

CryptoPrimitiveId::Uptr RandomGeneratorCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    CryptoPrimitiveId::Uptr aPrimitive{std::make_unique<CryptoPrimitiveIdImpl>(*m_PrimitiveId)};
    return aPrimitive;
}

// WolfCrypt Gets the seed (from OS) and key cipher for rng
bool RandomGeneratorCtxImpl::Seed(ReadOnlyMemRegion seed) noexcept
{
    // For RNG Global return false by default
    if (m_ExtensionService->getServiceData().getAlgId() == CtxAlgId::RNG_GLOBAL)
    {
        return false;
    }

    // Return true if service support operation
    return m_handler->sendReadOnlyMemRegion(ipc::ReqID::RngSeedROM, seed);
}

// WolfCrypt Gets the seed (from OS) and key cipher for rng
bool RandomGeneratorCtxImpl::Seed(const SecretSeed& seed) noexcept
{
    // For RNG Global or not kAllowRngInit return false
    if ((m_ExtensionService->getServiceData().getAlgId() == CtxAlgId::RNG_GLOBAL) ||
        (seed.GetAllowedUsage() != kAllowRngInit))
    {
        return false;
    }

    // Return true if service support operation
    return m_handler->setSeed(ipc::ReqID::RngSeed, seed.GetObjectId().mHandleId).HasValue();
}

// WolfCrypt Gets the seed (from OS) and key cipher for rng
bool RandomGeneratorCtxImpl::SetKey(const SymmetricKey& key) noexcept
{
    if ((m_ExtensionService->getServiceData().getAlgId() == CtxAlgId::RNG_GLOBAL) ||
        (key.GetAllowedUsage() != kAllowRngInit))
    {
        return false;
    }

    // Use the key if Service provider allows
    // Return true if service support operation
    return m_handler->setKey(ipc::ReqID::SetKey, key.GetObjectId().mHandleId).HasValue();
}

bool RandomGeneratorCtxImpl::AddEntropy(ReadOnlyMemRegion entropy) noexcept
{
    // For RNG Global return false by default
    if (m_ExtensionService->getServiceData().getAlgId() == CtxAlgId::RNG_GLOBAL)
    {
        return false;
    }

    // Return true if service support operation
    return m_handler->sendReadOnlyMemRegion(ipc::ReqID::RngAddEntropy, entropy);
}

core::Result<core::Vector<core::Byte>>
RandomGeneratorCtxImpl::Generate(std::uint32_t count) noexcept
{
    return m_handler->rngGenerate(count, m_ExtensionService->getServiceData().getAlgId());
}

CryptoProvider& RandomGeneratorCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
