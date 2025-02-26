/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "RandomGeneratorCtxImpl.hpp"
#include <cstdlib>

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
    RandomGeneratorCtx(),
    m_IsInitialized(false),
    m_handler{std::move(conn)},
    m_ExtensionService{iAlgId},
    m_PrimitiveId{iAlgId},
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

static void* RandomGeneratorCtxImpl::operator new(std::size_t count) noexcept
{
    return malloc(count);
}

static void RandomGeneratorCtxImpl::operator delete(void* ptr) noexcept
{
    free(ptr);
}

} // namespace cryp
} // namespace crypto
} // namespace ara
