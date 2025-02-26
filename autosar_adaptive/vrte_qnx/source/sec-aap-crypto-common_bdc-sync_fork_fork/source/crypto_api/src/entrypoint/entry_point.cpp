/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "entry_point.h"

#include "ActualInstanceSpecifier.hpp"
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto actualIspec = CreateActualInstanceSpecifier(iSpecify);
    if (!actualIspec)
    {
        return nullptr;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto serviceProvider =
        CryptoProviderRegistryFactory::GetInstance().GetProviderId(*actualIspec);
    if (!serviceProvider.HasValue())
    {
        LOG_ERROR << "cannot get provider for ispec:" << *actualIspec;
        return nullptr;
    }

    if (*serviceProvider == ipc::crypto_providers::PROVIDER_NOT_DEFINED)
    {
        LOG_ERROR << "no provider defined for instance specifier" << *actualIspec;
        return nullptr;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto connection = NewIpcConnection(ipc::CtxID::CryptoProvider,
                                       *serviceProvider,
                                       kAlgIdUndefined,
                                       ipc::kCryptoProviderTimeout);
    if (!connection)
    {
        LOG_ERROR << "failed to create ipc connection" << connection.Error().Message();
        return nullptr;
    }

    return std::make_unique<cryp::CryptoProviderImpl>(*serviceProvider,
                                                      std::move(connection).Value());
}

core::Result<SecureCounter> GetSecureCounter() noexcept
{
    return SecureCounter{};
}

core::Result<core::Vector<core::Byte>> GenerateRandomData(std::uint32_t count) noexcept
{
    const CryptoAlgId algId{CtxAlgId::RNG_GLOBAL};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto connection =
        NewIpcConnection(ipc::CtxID::RngCtx, ipc::crypto_providers::WOLFCRYPT_PROVIDER, algId);
    if (!connection)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kBusyResource);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rng = std::make_unique<cryp::RandomGeneratorCtxImpl>(algId,
                                                              nullptr,
                                                              std::move(connection).Value());
    return rng->Generate(count);
}

keys::KeyStorageProvider::Uptr LoadKeyStorageProvider() noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::KeyStorageProvider);
    if (!conn)
    {
        LOG_ERROR << "ipc::Connect failed" << conn.Error().Message();
        return nullptr;
    }
    return std::make_unique<keys::KeyStorageProviderImpl>(std::move(conn).Value());
}

x509::X509Provider::Uptr LoadX509Provider() noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto conn = NewIpcConnection(ipc::CtxID::X509Provider);
    if (!conn)
    {
        LOG_ERROR << "ipc::Connect failed" << conn.Error().Message();
        return nullptr;
    }
    return std::make_unique<x509::X509ProviderImpl>(std::make_unique<x509::CertificateCreator>(),
                                                    std::move(conn).Value());
}

} // namespace crypto
} // namespace ara
