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

    ara::core::Result<ksp::KeySlotId>
    getKeySlotId(const ara::core::InstanceSpecifier& iSpec, uid_t peerUid) const override
    {
        return ara::core::Result<ksp::KeySlotId>::FromValue();
    }

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    getAssociatedProviderHandle(ksp::KeySlotId keyslotId) const override
    {
        return ara::core::Result<CryptoProviderHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    getPrototypeProps(ksp::KeySlotId keyslotId) const override
    {
        return ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    ara::core::Result<const svc::crypto::ksp::KeyDeploymentProperties>
    getKeyDeployment(const ksp::KeySlotId id) const
    {
        return ara::core::Result<const svc::crypto::ksp::KeyDeploymentProperties>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    }

    ara::core::Result<CryptoProviderConfigMapping> GetCryptoProviderConfigMapping() const override
    {
        return {{}};
    }
    ara::core::Result<CryptoProviderIdMapping> GetCryptoProviderIdMapping() const override
    {
        return {{}};
    }

    ara::core::Result<std::uint16_t> GetCryptoProviderId(
        const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid) const override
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
