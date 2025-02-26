#include <gmock/gmock.h>

#include "IpcCommonTypes.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "config/IKeyManagerConfig.hpp"
#include "config/flatcfg/EcuCfgKeyManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
using namespace svc::crypto;

static bool mockgetKeyMaterialFlag;

class MockEcuCfgKeyManagerConfig : public IKeyManagerConfig
{
public:
    MockEcuCfgKeyManagerConfig()
    {
    }
    ~MockEcuCfgKeyManagerConfig()
    {
    }

    using CryptoProviderHandleType = ara::crypto::ipc::crypto_providers::CryptoProviderId;

    ara::core::Result<void> parse()
    {
        return ara::core::Result<void>::FromValue();
    }

    ara::core::Result<const KeySlotIdVecType>
    getAllKeySlotIds(ara::crypto::ipc::crypto_providers::CryptoProviderId handletype) override
    {
        return ara::core::Result<const KeySlotIdVecType>::FromValue();
    }

    ara::core::Result<void>
    update(keystore::KeySlotIdType keyslotId,
           const keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
           const std::uint8_t* keyMaterial,
           std::size_t keyMaterialSize,
           std::uint32_t updateCounter = 0) override
    {
        return ara::core::Result<void>::FromValue();
    }

    ara::core::Result<keystore::KeySlotIdType>
    getKeySlotId(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const override
    {
        return ara::core::Result<keystore::KeySlotIdType>::FromValue();
    }

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(keystore::KeySlotIdType keyslotId) const override
    {
        return ara::core::Result<CryptoProviderHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    ara::core::Result<bool> isKeySlotEmpty(keystore::KeySlotIdType keyslotId) const override
    {
        return false;
    }

    ara::core::Result<void> Clear(keystore::KeySlotIdType keySlotId) override
    {
        return ara::core::Result<void>::FromValue();
    }

    ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(keystore::KeySlotIdType keyslotId) const override
    {
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    ara::core::Result<keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    getContentProps(keystore::KeySlotIdType keyslotId) const override
    {
        return ara::core::Result<
            keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromValue();
    }

    ara::core::Result<void> getKeyMaterial(keystore::KeySlotIdType keyslotId,
                                           std::uint8_t* buffer,
                                           std::size_t bufferSize) const override
    {
        if (mockgetKeyMaterialFlag == 1)
        {
            return ara::core::Result<void>::FromValue();
        }
        else
        {
            mockgetKeyMaterialFlag = 1;
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
        }
    }

    ara::core::Result<const std::uint32_t>
    getUpdateCounter(const keystore::KeySlotIdType keyslotId) const override
    {
        return ara::core::Result<const std::uint32_t>::FromValue();
    }

    ara::core::Result<CryptoProviderConfigMapping> GetCryptoProviderConfigMapping() const override
    {
        return {{}};
    }
};

IKeyManagerConfig& GetInstance()
{
    static MockEcuCfgKeyManagerConfig obj;
    return obj;
}

} // namespace config
} // namespace crypto
} // namespace svc
