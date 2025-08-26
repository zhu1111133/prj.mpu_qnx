#ifndef IKEYSLOTMANAGER_HPP
#define IKEYSLOTMANAGER_HPP

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"

#include "IKeyStorageProvider.hpp"
#include "KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{

///	@brief Interface class for Key Slot Manager  
/// @details Every KeySlot object on the library-side maintains the reference count on the corresponding element in the KeySlotManager 
class IKeySlotManager
{
public:
    using KeySlotVersionType = RuntimeVersionType;

    virtual ~IKeySlotManager() = default;

    virtual ara::core::Result<KeySlotIdType>
    loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid) = 0;
    virtual ara::core::Result<KeySlotIdType>
    loadKeySlot(const keystore::KeySlotIdType keySlotId) = 0;

    virtual ara::core::Result<void> openKeySlot(KeySlotIdType keySlotId, bool rwAccess) = 0;
    virtual void closeKeySlot(KeySlotIdType keySlotId, bool rwHandle) = 0;

    virtual void incrementRefCount(KeySlotIdType keySlotId) = 0;
    virtual void decrementRefCount(KeySlotIdType keySlotId) = 0;

    virtual ara::core::Result<CryptoObjectHandleType> loadKey(KeySlotIdType keySlotId) = 0;

    virtual ara::core::Result<KeySlotVersionType>
    getRuntimeVersionOfKeySlot(KeySlotIdType keySlotId) const = 0;
    virtual ara::core::Result<CryptoObjectHandleType>
    getResourceId(KeySlotIdType keySlotId) const = 0;

    virtual ara::core::Result<void>
    importToKeySlot(KeySlotIdType keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) = 0;
    virtual ara::core::Result<void> Clear(KeySlotIdType keySlotId) = 0;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
