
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
namespace keystore
{
KeySlotManager::KeySlotManager(std::shared_ptr<IMemoryManager> memManager,
                               std::shared_ptr<IRamKeyContainer> ramContainer):
    m_pMemoryManager(memManager),
    m_ramKeyContainer(ramContainer),
    m_keyMConfig(config::GetInstance())
{
}

auto KeySlotManager::loadKeySlot(const keystore::KeySlotIdType keySlotId)
    -> ara::core::Result<KeySlotIdType>
{
    return KeySlotIdType{};
}

auto KeySlotManager::loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid)
    -> ara::core::Result<KeySlotIdType>
{
    return ara::core::Result<KeySlotIdType>::FromError(CryptoErrc::kLogicFault);
}

void KeySlotManager::incrementRefCount(KeySlotIdType keySlotId)
{
}

void KeySlotManager::decrementRefCount(KeySlotIdType keySlotId)
{
}

ara::core::Result<void> KeySlotManager::Clear(KeySlotIdType keySlotId)
{
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::loadKeyMaterialToRam(KeySlotIdType keySlotId)
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<void> KeySlotManager::openKeySlot(KeySlotIdType keySlotId, bool rwAccess)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

void KeySlotManager::closeKeySlot(KeySlotIdType keySlotId, bool rwHandle)
{
}

ara::core::Result<CryptoObjectHandleType> KeySlotManager::loadKey(KeySlotIdType keySlotId)
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
}

auto KeySlotManager::getRuntimeVersionOfKeySlot(KeySlotIdType keySlotId) const
    -> ara::core::Result<KeySlotVersionType>
{
    return ara::core::Result<KeySlotVersionType>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<void>
KeySlotManager::importToKeySlot(KeySlotIdType keySlotId,
                                CryptoObjectHandleType cachedCryptoObjectHandle)
{
    return ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
}

ara::core::Result<CryptoObjectHandleType>
KeySlotManager::getResourceId(KeySlotIdType keySlotId) const
{
    return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kUnreservedResource);
}

} // namespace keystore
} // namespace crypto
} // namespace svc
