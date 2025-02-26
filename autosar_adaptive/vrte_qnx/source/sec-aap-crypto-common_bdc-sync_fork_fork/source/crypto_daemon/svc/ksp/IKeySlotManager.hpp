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
namespace ksp
{

///	@brief Interface class for Key Slot Manager  
/// @details Every KeySlot object on the library-side maintains the reference count on the corresponding element in the KeySlotManager 
class IKeySlotManager
{
public:
    using Sptr = std::shared_ptr<IKeySlotManager>;
    using KeySlotVersionType = RuntimeVersionType;

    virtual ~IKeySlotManager() = default;

    virtual ara::core::Result<KeySlotId>
    loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec, uid_t peerUid) = 0;
    virtual ara::core::Result<KeySlotId>
    loadKeySlot(const ksp::KeySlotId keySlotId) = 0;

    virtual ara::core::Result<void> openKeySlot(KeySlotId keySlotId, bool rwAccess) = 0;
    virtual void closeKeySlot(KeySlotId keySlotId, bool rwHandle) = 0;

    virtual void incrementRefCount(KeySlotId keySlotId) = 0;
    virtual void decrementRefCount(KeySlotId keySlotId) = 0;

    virtual ara::core::Result<CryptoObjectHandleType> loadKey(KeySlotId keySlotId,
                ara::crypto::CryptoObjectType expectedType) = 0;

    virtual ara::core::Result<KeySlotVersionType>
    getRuntimeVersionOfKeySlot(KeySlotId keySlotId) const = 0;
    virtual ara::core::Result<CryptoObjectHandleType>
    getResourceId(KeySlotId keySlotId) const = 0;

    //API copies the content from keyslot to another by duplicating the object
    virtual ara::core::Result<void>
    copyToKeySlot(KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) = 0;
    //API stores the content into the keyslot. The existing elements are cleared
    virtual ara::core::Result<void>
    saveToKeySlot(KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) = 0;
     //API does secured import to the keyslot as defined by the persistant handler of the keyslot
    virtual ara::core::Result<void>   
    importToKeySlot(KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) = 0;

    virtual ara::core::Result<void> Clear(KeySlotId keySlotId) = 0;
    virtual ara::core::Result<bool> isKeySlotEmpty(KeySlotId keySlotId) const = 0;

};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
