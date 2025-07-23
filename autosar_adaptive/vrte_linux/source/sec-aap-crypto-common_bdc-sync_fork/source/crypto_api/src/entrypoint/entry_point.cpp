/*
 * entry_point.cpp
 *
 *  Created on: Apr 2, 2019
 *      Author: silvi
 */

#include "entry_point.h"

#include "CryptoProviderImpl.hpp"
#include "CryptoProviderRegistryFactory.hpp"
#include "IpcConnectionHelper.hpp"
#include "RandomGeneratorCtxImpl.hpp"
#include "keys/KeyStorageProviderImpl.hpp"
#include "x509/X509ProviderImpl.hpp"

/// AUTOSAR Adaptive Platform namespace.
namespace ara
{
/// This namespace contains whole Cryptography related API splitted on functional
/// subdomains (daughter namespaces).
namespace crypto
{
cryp::CryptoProvider::Uptr LoadCryptoProvider(const core::InstanceSpecifier& iSpecify) noexcept
{
    const auto serviceProvider =
        CryptoProviderRegistryFactory::GetInstance().GetProviderId(iSpecify);
    if (!serviceProvider.HasValue())
    {
        CLOG_ERROR("cannot get provider for ispec: %s", iSpecify.ToString().data());
        return nullptr;
    }

    if (*serviceProvider == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        CLOG_ERROR("no provider defined for instance specifier '%s'", iSpecify.ToString().data());
        return nullptr;
    }

    auto connection = NewIpcConnection(ipc::CtxID::CryptoProvider, *serviceProvider);
    if (connection == nullptr)
        return nullptr;

    return std::make_unique<cryp::CryptoProviderImpl>(*serviceProvider, std::move(connection));
}

core::Result<SecureCounter> GetSecureCounter() noexcept
{
    return SecureCounter{};
}

core::Result<core::Vector<core::Byte>> GenerateRandomData(std::uint32_t count) noexcept
{
    auto connection =
        NewIpcConnection(ipc::CtxID::RngCtx, ipc::crypto_providers::WOLFCRYPT_PROVIDER);
    if (!connection)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kBusyResource);
    }
    auto rng = std::make_unique<cryp::RandomGeneratorCtxImpl>(CtxAlgId::RNG_GLOBAL,
                                                              nullptr,
                                                              std::move(connection));
    return rng->Generate(count);
}

keys::KeyStorageProvider::Uptr LoadKeyStorageProvider() noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::KeyStorageProvider);
    if (!conn)
    {
        CLOG_ERROR("ipc::Connect failed");
        return nullptr;
    }
    return std::make_unique<keys::KeyStorageProviderImpl>(std::move(conn));
}

x509::X509Provider::Uptr LoadX509Provider() noexcept
{
    auto conn = NewIpcConnection(ipc::CtxID::X509Provider);
    if (!conn)
    {
        CLOG_ERROR("ipc::Connect failed");
        return nullptr;
    }
    return std::make_unique<x509::X509ProviderImpl>(std::make_unique<x509::CertificateCreator>(),
                                                    std::move(conn));
}

} // namespace crypto
} // namespace ara
