
#include "ksp/KeySlotManager.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

#include "ksp/IKeyStorageProvider.hpp"

#include "CryptoLog.hpp"
#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace ksp
{
KeySlotManager::KeySlotManager(IDeploymentManager::Sptr deploymentManager,
                               IRuntimeKeyContainer::Sptr runtimeContainer):
    m_pDeploymentManager(deploymentManager),
    m_runtimeKeyContainer(runtimeContainer),
    m_keyMConfig(config::GetInstance())
{
}

auto KeySlotManager::loadKeySlot(const ksp::KeySlotId keySlotId)
    -> ara::core::Result<KeySlotId>
{
    return KeySlotId{};
}

auto KeySlotManager::loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid)
    -> ara::core::Result<KeySlotId>
{
    return ara::core::Result<KeySlotId>::FromError(CryptoErrc::kLogicFault);
}

void KeySlotManager::incrementRefCount(KeySlotId keySlotId)
{
}

void KeySlotManager::decrementRefCount(KeySlotId keySlotId)
{
}

ara::core::Result<void> KeySlotManager::Clear(KeySlotId keySlotId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::loadKeyMaterialToRam(KeySlotId keySlotId,
                                     deployment::IPersistantKeyManager::Sptr keyHandler)
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<void> KeySlotManager::openKeySlot(KeySlotId keySlotId, bool rwAccess)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

void KeySlotManager::closeKeySlot(KeySlotId keySlotId, bool rwHandle)
{
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::loadKey(KeySlotId keySlotId, ara::crypto::CryptoObjectType expectedType)
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

auto KeySlotManager::getRuntimeVersionOfKeySlot(KeySlotId keySlotId) const
    -> ara::core::Result<KeySlotVersionType>
{
    return ara::core::Result<KeySlotVersionType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<void>
KeySlotManager::importToKeySlot(KeySlotId keySlotId,
                                CryptoObjectHandleType cachedCryptoObjectHandle)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::getResourceId(KeySlotId keySlotId) const
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<bool> KeySlotManager::isKeySlotEmpty(KeySlotId keySlotId) const
{
    return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
}

ara::core::Result<void>
KeySlotManager::copyToKeySlot(KeySlotId keySlotId,
                              CryptoObjectHandleType cachedCryptoObjectHandle)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<void>
KeySlotManager::saveToKeySlot(KeySlotId keySlotId,
                              CryptoObjectHandleType cachedCryptoObjectHandle)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

} // namespace ksp
} // namespace crypto
} // namespace svc
