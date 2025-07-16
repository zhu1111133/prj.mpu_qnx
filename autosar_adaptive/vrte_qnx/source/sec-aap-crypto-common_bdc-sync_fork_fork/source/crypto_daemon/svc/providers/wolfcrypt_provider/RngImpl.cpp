/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
std::mutex RngImpl::mGlobalRngMutex{};
std::unique_ptr<WC_RNG, RngImpl::DeleteRng> RngImpl::mGlobalRng{};

void RngImpl::DeleteRng::operator()(WC_RNG* rng) const
{
    static_cast<void>(wc_FreeRng(rng));
    delete rng;
}

RngImpl::RngImpl(ara::crypto::CryptoAlgId algId): Rng(), mAlgId{algId}
{
    std::unique_lock<std::mutex> l{mGlobalRngMutex};
    if (!mGlobalRng)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rng = std::make_unique<WC_RNG>();
        mGlobalRng.reset(rng.release());
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto rc = wc_InitRng(mGlobalRng.get());
        if (rc < 0)
        {
            LOG_WC_ERROR("wc_InitRng for RNG/GLOBAL failed", rc);

            RngImpl::DeleteRng& deleter{mGlobalRng.get_deleter()};
            // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
            auto* released = mGlobalRng.release();
            deleter(released);
        }
        else
        {
            LOG_INFO << "RNG/GLOBAL initialized";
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = Free();
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rng = std::make_unique<WC_RNG>();
    mLocalRng.reset(rng.release());
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_InitRng(mLocalRng.get());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc RngImpl::IsGlobalInitialized()
{
    if (!RngImpl::mGlobalRng)
    {
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc RngImpl::Generate(std::uint8_t* out, size_t outSize)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] used in RngImpl.cpp - WI #51717
    WC_RNG* rng{nullptr};

    switch (mAlgId)
    {
    case ara::crypto::CtxAlgId::RNG_GLOBAL:
    {
        if (!RngImpl::mGlobalRng)
        {
            LOG_ERROR << "global rng not inited";
            return ara::crypto::CryptoErrc::kRuntimeFault;
        }
        rng = mGlobalRng.get();
    }
    break;
    case ara::crypto::CtxAlgId::RNG_LOCAL:
    {
        rng = mLocalRng.get();
    }
    break;
    default:
    {
        LOG_ERROR << "unexpected alg id:" << mAlgId;
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, size not > word32 max
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_RNG_GenerateBlock(rng, out, static_cast<word32>(outSize));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc RngImpl::Free()
{
    if (!mLocalRng)
    {
        return ara::crypto::CryptoErrc::kNoError;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_FreeRng(mLocalRng.get());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_FreeRng", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    mLocalRng = nullptr;
    return ara::crypto::CryptoErrc::kNoError;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::Seed(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    return ara::crypto::CryptoErrc::kBusyResource;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::Seed(const std::uint32_t objId)
{
    static_cast<void>(objId);
    return ara::crypto::CryptoErrc::kUnsupported;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::SetKey(const std::uint32_t objId)
{
    static_cast<void>(objId);
    return ara::crypto::CryptoErrc::kUnsupported;
}

// Wolfssl don't support
ara::crypto::CryptoErrc RngImpl::AddEntropy(const ara::crypto::ReadOnlyMemRegion in)
{
    static_cast<void>(in);
    return ara::crypto::CryptoErrc::kUnsupported;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
