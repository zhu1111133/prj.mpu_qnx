#ifndef KEYSTORAGEPROVIDERFACTORY_HPP
#define KEYSTORAGEPROVIDERFACTORY_HPP

#include <memory>
#include <vector>

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"

#include "IpcCommonTypes.hpp"

#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"

#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
class KeyStorageProviderFactory
{
public:
    static KeyStorageProviderFactory& GetInstance();
    bool init();

    ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
    Get(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const;

    ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
    Get(KeySlotIdType keySlotId) const;

    ara::core::Result<std::reference_wrapper<IKeyStorageProvider>>
    Get(ara::crypto::ipc::crypto_providers::CryptoProviderId cryptoProviderHandle) const;

private:
    KeyStorageProviderFactory();

    ara::core::Vector<std::unique_ptr<IKeyStorageProvider>> m_keyStorageProvider;
    ara::core::Map<ara::crypto::ipc::crypto_providers::CryptoProviderId, IKeyStorageProvider&>
        m_keyStorageProvidersByCryptoProviderHandle;

    config::IKeyManagerConfig& m_config;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
