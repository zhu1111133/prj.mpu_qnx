#include "RngImpl.hpp"

#include "providers/wolfcrypt_provider/util/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
// Initialize Global Rng
std::mutex RngImpl::mGlobalRngMutex;
std::unique_ptr<WC_RNG, RngImpl::DeleteRng> RngImpl::mGlobalRng;

void RngImpl::DeleteRng::operator()(WC_RNG* rng) const
{
    int rc = wc_FreeRng(rng);
    CLOG_INFO("Free Global rng rc = %d", rc);

    delete rng;
}

RngImpl::RngImpl(): Rng()
{
    std::unique_lock<std::mutex> l{mGlobalRngMutex};
    if (!mGlobalRng)
    {
        auto rng = std::make_unique<WC_RNG>();
        mGlobalRng.reset(rng.release());
        int rc = wc_InitRng(mGlobalRng.get());
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_InitRng for RNG/GLOBAL failed", rc);
            static_cast<void>(mGlobalRng.release());
        }
        else
        {
            CLOG_INFO("RNG/GLOBAL initialized");
        }
    }
}

RngImpl::~RngImpl()
{
    static_cast<void>(Free());
}

ara::crypto::CryptoErrc RngImpl::Init()
{
    // first Free() wolfcrypt_provider resources, then reset ptr
    auto err = Free();
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    auto rng = std::make_unique<WC_RNG>();
    mLocalRng.reset(rng.release());
    int rc = wc_InitRng(mLocalRng.get());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc RngImpl::IsGlobalInitialized()
{
    ara::crypto::CryptoErrc err = ara::crypto::CryptoErrc::kNoError;

    if (RngImpl::mGlobalRng)
    {
        err = ara::crypto::CryptoErrc::kNoError;
    }
    else
    {
        err = ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return err;
}

ara::crypto::CryptoErrc RngImpl::Generate(std::uint8_t* out, size_t outSize, std::uint64_t iAlgId)
{
    std::uint64_t algId = ara::crypto::CtxAlgId::RNG_GLOBAL;
    if (iAlgId == ara::crypto::CtxAlgId::RNG_LOCAL)
    {
        algId = ara::crypto::CtxAlgId::RNG_LOCAL;
    }
    CLOG_INFO("algId = %lu", algId);

    if (((iAlgId == ara::crypto::CtxAlgId::RNG_GLOBAL) && (RngImpl::mGlobalRng != nullptr)) ||
        (iAlgId == ara::crypto::CtxAlgId::RNG_LOCAL))
    {
        WC_RNG* rng =
            (iAlgId == ara::crypto::CtxAlgId::RNG_GLOBAL) ? mGlobalRng.get() : mLocalRng.get();
        int rc = wc_RNG_GenerateBlock(rng, out, static_cast<word32>(outSize));
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        return ara::crypto::CryptoErrc::kNoError;
    }
    return ara::crypto::CryptoErrc::kRuntimeFault;
}

ara::crypto::CryptoErrc RngImpl::Free()
{
    if (!mLocalRng)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }
    int rc = wc_FreeRng(mLocalRng.get());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_FreeRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    mLocalRng = nullptr;
    return ara::crypto::CryptoErrc::kNoError;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::Seed(const std::uint8_t* in, const size_t inSize)
{
    static_cast<void>(in);
    static_cast<void>(inSize);

    return ara::crypto::CryptoErrc::kBusyResource;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::Seed(const std::uint32_t iSeedGuid)
{
    static_cast<void>(iSeedGuid);
    return ara::crypto::CryptoErrc::kUnsupported;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::SetKey(const std::uint32_t iKeyGuid)
{
    static_cast<void>(iKeyGuid);
    return ara::crypto::CryptoErrc::kUnsupported;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::AddEntropy(const std::uint8_t* in, const size_t inSize)
{
    static_cast<void>(in);
    static_cast<void>(inSize);

    return ara::crypto::CryptoErrc::kUnsupported;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
