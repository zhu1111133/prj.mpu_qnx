#include "RandomGeneratorCtxImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
using namespace ipc;

RandomGeneratorCtxImpl::RandomGeneratorCtxImpl(AlgId iAlgId,
                                               CryptoProvider* cryptoProvider,
                                               ipc::Connection::Uptr&& conn) noexcept:
    m_IsInitialized(false),
    m_Provider{cryptoProvider}
{
}

RandomGeneratorCtxImpl::~RandomGeneratorCtxImpl() noexcept
{
}

bool RandomGeneratorCtxImpl::IsInitialized() const noexcept
{
    return true;
}

ExtensionService::Uptr RandomGeneratorCtxImpl::GetExtensionService() const noexcept
{
    return {};
}

CryptoPrimitiveId::Uptr RandomGeneratorCtxImpl::GetCryptoPrimitiveId() const noexcept
{
    return {};
}

bool RandomGeneratorCtxImpl::Seed(ReadOnlyMemRegion seed) noexcept
{
    return true;
}

bool RandomGeneratorCtxImpl::Seed(const SecretSeed& seed) noexcept
{
    return true;
}

bool RandomGeneratorCtxImpl::SetKey(const SymmetricKey& key) noexcept
{
    return true;
}

bool RandomGeneratorCtxImpl::AddEntropy(ReadOnlyMemRegion entropy) noexcept
{
    return true;
}

core::Result<core::Vector<core::Byte>>
RandomGeneratorCtxImpl::Generate(std::uint32_t count) noexcept
{
    return {{}};
}

CryptoProvider& RandomGeneratorCtxImpl::MyProvider() const noexcept
{
    return *m_Provider;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
