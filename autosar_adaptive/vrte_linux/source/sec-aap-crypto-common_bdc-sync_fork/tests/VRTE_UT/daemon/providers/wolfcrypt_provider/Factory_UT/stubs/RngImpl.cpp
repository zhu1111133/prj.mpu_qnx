#include "providers/wolfcrypt_provider/RngImpl.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
using namespace ara::crypto;

// Initialize Global Rng
std::mutex RngImpl::mGlobalRngMutex;
std::unique_ptr<WC_RNG, RngImpl::DeleteRng> RngImpl::mGlobalRng;

RngImpl::RngImpl()
{
}

RngImpl::~RngImpl()
{
}

CryptoErrc RngImpl::Init()
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::IsGlobalInitialized()
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::Generate(std::uint8_t* out, size_t outSize, std::uint64_t iAlgId)
{
    return CryptoErrc::kNoError;
}

CryptoErrc RngImpl::Free()
{
    return CryptoErrc::kNoError;
}

// Wolfssl don't support
CryptoErrc RngImpl::Seed(const std::uint8_t* in, const size_t inSize)
{
    return CryptoErrc::kNoError;
}

// Wolfssl don't support
CryptoErrc RngImpl::Seed(const std::uint32_t iSeedGuid)
{
    return CryptoErrc::kNoError;
}

// Wolfssl don't support
CryptoErrc RngImpl::SetKey(const std::uint32_t iKeyGuid)
{
    return CryptoErrc::kNoError;
}

// Wolfssl don't support
CryptoErrc RngImpl::AddEntropy(const std::uint8_t* in, const size_t inSize)
{
    return CryptoErrc::kNoError;
}

void RngImpl::DeleteRng::operator()(WC_RNG* rng) const
{
    delete rng;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
