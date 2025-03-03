//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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

#include "RuntimeKeyContainer.hpp"
#include "config/ConfigFactory.hpp"

#include "deployment/IPersistantKeyManager.hpp"
#include "IDeploymentManager.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
class KeySlotManager : public IKeySlotManager
{
public:
    using KeySlotVersionType = IKeySlotManager::KeySlotVersionType;

    KeySlotManager(IDeploymentManager::Sptr deploymentManager,
                   IRuntimeKeyContainer::Sptr runtimeContainer);

    ara::core::Result<KeySlotId> loadKeySlot(const ara::core::InstanceSpecifier& instanceSpec,
                                                 uid_t peerUid) override;
    ara::core::Result<KeySlotId> loadKeySlot(const ksp::KeySlotId keySlotId) override;

    ara::core::Result<void> openKeySlot(KeySlotId keySlotId, bool rwAccess) override;
    void closeKeySlot(KeySlotId keySlotId, bool rwHandle) override;

    void incrementRefCount(KeySlotId keySlotId) override;
    void decrementRefCount(KeySlotId keySlotId) override;

    /*
        1. look into key slot table for keySlotId
        2. if present, check if a cachedRHandle is valid
        3. if cachedRHandle present, increment ref count on resource table
        4. if not, loadKeyMaterialToRam()
    */
    ara::core::Result<CryptoObjectHandleType> loadKey(KeySlotId keySlotId,
                ara::crypto::CryptoObjectType expectedType) override;

    ara::core::Result<KeySlotVersionType>
    getRuntimeVersionOfKeySlot(KeySlotId keySlotId) const override;
    ara::core::Result<CryptoObjectHandleType> getResourceId(KeySlotId keySlotId) const override;

    /**
     * @brief The functions copies the crypto object into
     * the keyslot given. It checks if the source crypto
     * object is matching the target type of the keyslot
     * before copying. The copying opereation makes a copy
     * of the source crypto object to save to the destination
     * keyslot.
     *
     * @param keySlotId
     * @param cachedCryptoObjectHandle
     * @return ara::core::Result<void>
     */
    ara::core::Result<void>
    copyToKeySlot(KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) override;

    /**
     * @brief The function saves the crypto object inside the
     * keyslot given. The function checks if the source object
     * is compatible with the keyslot target type befor saving
     * Old content if present in the keyslot are deleted before
     * saving the new object inside the keyslot
     *
     * @param keySlotId
     * @param cachedCryptoObjectHandle
     * @return ara::core::Result<void>
     */
    ara::core::Result<void>
    saveToKeySlot(KeySlotId keySlotId, CryptoObjectHandleType cachedCryptoObjectHandle) override;

    /**
     * @brief The function imports the crypto object into
     * the keyslot. The object should be in the required
     * format supported by the underlying Persistant Key
     * Manager which manages the key slot. The function
     * will also checks if the impor to the key slot is
     * allowed and if the crypto object being imported is
     * compatible with the target datatype of the keyslot
     *
     * @param keySlotId
     * @param cachedCryptoObjectHandle
     * @return ara::core::Result<void>
     */
    ara::core::Result<void>
    importToKeySlot(KeySlotId keySlotId,
                    CryptoObjectHandleType cachedCryptoObjectHandle) override;
    ara::core::Result<void> Clear(KeySlotId keySlotId) override;

    ara::core::Result<bool> isKeySlotEmpty(KeySlotId keySlotId) const override;

private:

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
        deployment::IPersistantKeyManager::Sptr keyHandler; /*!<PersistantKeyMgr impl. which handles storage of key in keyslot*/
    };

    ara::core::Map<KeySlotId, KeySlotTableDynamicContentType> m_keySlotTable;

    ara::core::Result<CryptoObjectHandleType>
    loadKeyMaterialToRam(KeySlotId keySlotId,
                         deployment::IPersistantKeyManager::Sptr keyHandler);

    /**
     * @brief The function checks if modifying, importing the
     * key into the keyslot is allowed. it also checks if the
     * source data is compatible with the target keyslot type
     *
     * @param keySlotId
     * @param sourceContentProps
     * @return ara::core::Result<void>
     */
    template<typename T>
    ara::core::Result<void>
    doKeySlotUpdate(KeySlotId keySlotId, CryptoObjectHandleType sourceHandle, T updateFunc);

    mutable std::recursive_mutex m_mutex;

    IDeploymentManager::Sptr m_pDeploymentManager;
    IRuntimeKeyContainer::Sptr m_runtimeKeyContainer;


    config::IKeyManagerConfig& m_keyMConfig;
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
