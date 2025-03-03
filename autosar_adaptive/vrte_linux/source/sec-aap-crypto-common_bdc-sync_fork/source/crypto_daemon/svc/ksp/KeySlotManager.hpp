#ifndef COMMON_KEYSLOTMANAGER_HPP
#define COMMON_KEYSLOTMANAGER_HPP

#include <memory>
#include <mutex>

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/crypto/keys/elementary_types.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "IKeySlotManager.hpp"
#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"

#include "IMemoryManager.hpp"

#include "RamKeyContainer.hpp"
#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{

///	@brief KeySlots are handled by the KeySlotManager class
/// @details KeySlotManager is maintaining the reference count 
class KeySlotManager : public IKeySlotManager
{
public:
    using KeySlotVersionType = IKeySlotManager::KeySlotVersionType;

    KeySlotManager(std::shared_ptr<IMemoryManager> memManager,
                   std::shared_ptr<IRamKeyContainer> ramContainer);

    ara::core::Result<KeySlotIdType> loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec,
                                                 uid_t peerUid) override;
    ara::core::Result<KeySlotIdType> loadKeySlot(const keystore::KeySlotIdType keySlotId) override;

    ara::core::Result<void> openKeySlot(KeySlotIdType keySlotId, bool rwAccess) override;
    void closeKeySlot(KeySlotIdType keySlotId, bool rwHandle) override;

    void incrementRefCount(KeySlotIdType keySlotId) override;
    void decrementRefCount(KeySlotIdType keySlotId) override;

    /*
        1. look into key slot table for keySlotId
        2. if present, check if a cachedRHandle is valid
        3. if cachedRHandle present, increment ref count on resource table
        4. if not, loadKeyMaterialToRam()
    */
    ara::core::Result<CryptoObjectHandleType> loadKey(KeySlotIdType keySlotId) override;

    ara::core::Result<KeySlotVersionType>
    getRuntimeVersionOfKeySlot(KeySlotIdType keySlotId) const override;
    ara::core::Result<CryptoObjectHandleType> getResourceId(KeySlotIdType keySlotId) const override;

    ara::core::Result<void>
    importToKeySlot(KeySlotIdType keySlotId,
                    CryptoObjectHandleType cachedCryptoObjectHandle) override;
    ara::core::Result<void> Clear(KeySlotIdType keySlotId) override;

private:
    ara::core::Result<CryptoObjectHandleType> loadKeyMaterialToRam(KeySlotIdType keySlotId);

    using KeySlotTableRefCountType = std::uint32_t;
    using KeySlotTableCachedRHandleType = CryptoObjectHandleType;

    using KeySlotTableDynamicContentType = struct
    {
        KeySlotVersionType version;
        KeySlotTableRefCountType refCount;
        KeySlotTableCachedRHandleType cachedRHandle;
        bool isEmpty;
        bool busy;
        ara::crypto::keys::TransactionId asscoiatedTransactionId;
        std::uint32_t updateCounter;
        ;
    };

    ara::core::Map<KeySlotIdType, KeySlotTableDynamicContentType> m_keySlotTable;

    mutable std::recursive_mutex m_mutex;

    // TODO: Proper integration (references or pointer or whatever with dependency injection)
    std::shared_ptr<IMemoryManager> m_pMemoryManager;
    std::shared_ptr<IRamKeyContainer> m_ramKeyContainer;

    config::IKeyManagerConfig& m_keyMConfig;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
