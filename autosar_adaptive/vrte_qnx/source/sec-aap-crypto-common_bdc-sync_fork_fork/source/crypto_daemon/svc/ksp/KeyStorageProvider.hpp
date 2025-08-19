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
#ifndef SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDER
#define SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDER

#include <memory>

#include "IKeyStorageProvider.hpp"

#include "IKeySlotManager.hpp"

#include "config/IKeyManagerConfig.hpp"

#include "IRuntimeKeyContainer.hpp"
#include "IDeploymentManager.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{

///	@brief KeyStorageProvider class , has methods to load keyslot and return KeySlot HandleType
/// @details IOInterfaces are handled by the KeyStorageProvider class
class KeyStorageProvider : public IKeyStorageProvider
{
public:
    KeyStorageProvider(IRuntimeKeyContainer::Sptr pruntimeKeyContainer,
                       IKeySlotManager::Sptr pkeySlotManager,
                       config::IKeyManagerConfig& config);
    virtual ~KeyStorageProvider() override;

    // Internal need
    virtual ara::core::Result<void>
    LoadAllKeySlots(ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle) override;

    // AR KeyStorageProvider
    virtual ara::core::Result<KeySlotHandleType>
    LoadKeySlot(const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid) override;

    // AR KeySlot usage
    virtual ara::core::Result<IOInterfaceHandleType> OpenKeySlot(const KeySlotHandleType& keySlot,
                                                                 bool subscribeForUpdates = false,
                                                                 bool writeable = false) override;
    virtual void ReleaseKeySlotObject(const KeySlotHandleType& keySlot) override;

    virtual ara::core::Result<bool> IsKeySlotEmpty(const KeySlotHandleType& keySlot) const override;
    virtual ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetKeySlotContentProps(const KeySlotHandleType& keySlot) const override;
    virtual ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
    GetKeySlotPrototypeProps(const KeySlotHandleType& keySlot) const override;
    virtual ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetAssociatedProviderHandle(const KeySlotHandleType& keySlot) const override;

    virtual ara::core::Result<void> ClearKeySlot(const KeySlotHandleType& keySlot) override;
    virtual ara::core::Result<CryptoObjectHandleType>
    SaveCopyToKeySlot(KeySlotHandleType& destKeySlot,
                      const IOInterfaceHandleType& sourceIoi) override;

    // IOInterface usage
    virtual void CloseIOInterface(const IOInterfaceHandleType& sourceIoi) override;

    virtual ara::core::Result<bool>
    IsIOInterfaceValid(const IOInterfaceHandleType& sourceIoi) const override;

    virtual ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetIOInterfaceContentProps(const IOInterfaceHandleType& ioiHandle) const override;

    virtual ara::core::Result<void> SetIOInterfaceData(IOInterfaceHandleType& ioi,
                                                       const CryptoObject& cryptoObject) override;

    // Handling of CryptoObjects
    virtual ara::core::Result<void>
    SaveCryptoObject(IOInterfaceHandleType& destIoi,
                     const CryptoObjectHandleType& sourceCryptoObject) override;

    // Used by CryptoProvider Functions
    virtual ara::core::Result<IOInterfaceHandleType>
    AllocVolatileContainer(CryptoObjectContainerProps targetContainerType,
                           std::size_t size = 0) override;

    virtual ara::core::Result<CryptoObjectHandleType>
    LoadFromIOInterface(const IOInterfaceHandleType& ioi,
                        ara::crypto::CryptoObjectType expectedType) override;
    // TODO: Re-check APIs regarding memory usage -> SRAM / MemoryManager when unencrypted? and
    // usage of vector
    // TODO: Also check usage or ReadOnlyMemRegion
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
                       CryptoMaterialEncodingFormat objectEncoding,
                       ara::crypto::Serializable::FormatId formatId =
                           ara::crypto::Serializable::kFormatDefault) const override;

    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportFromIOInterface(const IOInterfaceHandleType& ioi,
                          CryptoMaterialEncodingFormat objectEncoding,
                          ara::crypto::Serializable::FormatId formatId =
                              ara::crypto::Serializable::kFormatDefault) const override;

    virtual ara::core::Result<void> ImportToIOInterface(
        IOInterfaceHandleType& destIoi,
        ara::crypto::ReadOnlyMemRegion serialized,
        ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle,
        ara::crypto::CryptoObjectType expectedType = ara::crypto::CryptoObjectType::kUndefined,
        bool isExportable = false) override;

    virtual ara::core::Result<ResourceId>
    InsertCryptoObject(const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize) override;
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetCryptoObjectContentProps(ResourceId resourceId) const override;
    virtual ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
    GetCryptoObjectData(ResourceId resourceId) const override;
    virtual ara::core::Result<void> IncrementRefCountCryptoObject(ResourceId resourceId) override;
    virtual ara::core::Result<void> DecrementRefCountCryptoObject(ResourceId resourceId) override;
    virtual ara::core::Result<ResourceId>
    FindPublicKey(ResourceId privKeyResourceId) const override;

private:
    ara::core::Result<CryptoObjectHandleType>
    loadCryptoMaterialFromKeySlot(const IOInterfaceHandleType& ioiHandle,
                                  ara::crypto::CryptoObjectType expectedType);
    ara::core::Result<CryptoObjectHandleType>
    loadCryptoMaterialFromContainer(const IOInterfaceHandleType& ioiHandle,
                                    ara::crypto::CryptoObjectType expectedType);
    bool isIoiKeySlot(const IOInterfaceHandleType& ioiHandle) const;

    ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
    getContainerProps(const IOInterfaceHandleType& ioiHandle) const;

    // TODO: Maybe some cleaner impl
    // coverity[autosar_cpp14_a8_5_2_violation] Leads to narrowing conversion
    static const std::uint32_t MAX_IOI_KEYSLOT_RANGE = (1 << 31);

    std::shared_ptr<IRuntimeKeyContainer>
        m_runtimeKeyContainer; // TODO: make this a unique pointer and
                               // dont pass reference to key slot table
    std::shared_ptr<IKeySlotManager> m_keySlotManager;
    config::IKeyManagerConfig& m_keyManagerConfig;
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_SVC_KSP_KEYSTORAGEPROVIDER */
