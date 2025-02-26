//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2017-2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef RUNTIMEKEYCONTAINER_HPP
#define RUNTIMEKEYCONTAINER_HPP

#include <limits>
#include <memory>
#include <mutex>
#include <queue>

#include "ara/core/result.h"

#include "IRuntimeKeyContainer.hpp"
#include "config/ConfigFactory.hpp"
#include "KeyStorageProviderHandles.hpp"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "IDeploymentManager.hpp"

#include "BytesUtil.hpp"


namespace svc
{
namespace crypto
{
namespace ksp
{
class RuntimeKeyContainer : public IRuntimeKeyContainer
{
public:
    // Constructors and destructors
    RuntimeKeyContainer(IDeploymentManager::Sptr deploymentManager);
    ~RuntimeKeyContainer() override;

    // Insert existing elements
    ara::core::Result<ResourceId>
        Insert(
            const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
            const std::uint8_t* keyData,
            size_t keyDataSize,
            bool isReadOnly) override;

    ara::core::Result<ResourceId> DuplicateElement(ResourceId resourceId, bool isReadOnly) override;

    // Find key material (Only RO elements) ..
    ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
        GetData(ResourceId resourceId) const override;

    ara::core::Result<ResourceId> FindPublicKey(ResourceId privKeyResourceId) const override;

    /// @brief: add a new row in ram table
    ara::core::Result<ResourceId>
        AllocateElement(
            const ksp::IKeyStorageProvider::CryptoObjectContainerProps& materialInfo,
            size_t len = 0) override;

    // Modify elements (Only RW elements) ..
    ara::core::Result<void>
        SetKeyObjectData(
            ResourceId resourceId,
            const IKeyStorageProvider::CryptoMaterialContentPropertiesType& props,
            const std::uint8_t* v,
            size_t len) override;

    ara::core::Result<void> CopyElement(ResourceId destResourceId,
                                        ResourceId srcResourceId) override;
    ara::core::Result<void> Clear(ResourceId resourceId) override;

    // RW / RO state handling ..
    ara::core::Result<void> MarkElementReadOnly(ResourceId resourceId) override;
    ara::core::Result<bool> IsElementReadOnly(ResourceId resourceId) const override;

    // Management operations ..
    ara::core::Result<void> IncrementRefCount(ResourceId resourceId) override;
    ara::core::Result<void> DecrementRefCount(ResourceId resourceId) override;
    ara::core::Result<std::size_t> GetPayloadCapacity(ResourceId resourceId) const override;

    // New ..
    ara::core::Result<bool> IsElementEmpty(ResourceId resourceId) const override;
    ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(ResourceId resourceId) const override;

    /**
     * @brief Get the Crypto Object which is a combination
     * data and contentProps from the RamKey Container
     * identified by the given resourceId
     *
     * @param resourceId
     * @return ara::core::Result<const CryptoObjec>
     */
    ara::core::Result<const ksp::IKeyStorageProvider::CryptoObject>
    GetCryptoObject(ResourceId resourceId) const override;

    /**
     * @brief Get the Export Data object which will be a
     * combination of the securely exported data and its
     * properties from the RamKEy container idetified by
     * the given resourceId
     * 
     * @param resourceId 
     * @return ara::core::Result<CryptoObject> 
     */
    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetExportData(ResourceId resourceId) override;

    /**
     * @brief Get the Plain Text Data object which will
     * be combination of the data in plaintext form and 
     * its content properties. Plaintext data will not be
     * obtained if it is not allowed by the underlying key
     * handler
     * 
     * @param resourceId 
     * @return ara::core::Result<CryptoObject> 
     */
    ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
    GetPlainTextData(ResourceId resourceId) override;

    /**
     * @brief Imports the data into the resource id. The importData
     * is a combination of the secured import data according to the
     * underlying key handler and its content properties
     * 
     * @param resourceId 
     * @param importData : data + properties
     * @return ara::core::Result<void> 
     */
    ara::core::Result<void>
    ImportData(ResourceId resourceId, ksp::IKeyStorageProvider::CryptoObject importData) override;

private:
    using ResourceReferenceCounterType = std::uint32_t;
    struct ResourceTableRowType
    {
        ResourceReferenceCounterType refCount;
        IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        deployment::IRuntimeObject::Sptr dataHandler;
        bool readOnly{};
    };

    ara::core::Map<ResourceId, ResourceTableRowType> m_ResourceTable;

    static constexpr ResourceId MAX_ALLOWED_HANDLEID{0x7FFF'FFFFUL};

    ResourceId m_runningResourceIdCounter = 0U;
    // Data structure to keep track of the freed RuntimeKeyContainers.
    std::queue<ResourceId> m_freedResourceIds;
    ResourceId getNextFreeHandle();

    IDeploymentManager::Sptr m_pDeploymentManager;
    mutable std::recursive_mutex m_mutex;
};

} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
