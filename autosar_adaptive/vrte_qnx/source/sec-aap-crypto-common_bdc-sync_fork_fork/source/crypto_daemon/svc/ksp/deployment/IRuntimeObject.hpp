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

#ifndef KSP_IRUNTIMEOBJECT_HPP
#define KSP_IRUNTIMEOBJECT_HPP

#include <ksp/KeyStorageProviderHandles.hpp>
#include <ksp/IKeyStorageProvider.hpp>

namespace svc
{
namespace crypto
{
namespace ksp 
{
namespace deployment
{

class IRuntimeObject
{
public:
    using Sptr = std::shared_ptr<IRuntimeObject>;
    using RuntimeHandle = void*;
    using RuntimeData = ksp::IKeyStorageProvider::CryptoObjectData;
    using RuntimeObjectType = ksp::IKeyStorageProvider::CryptoObject;

    virtual ~IRuntimeObject() = default;

    /**
     * @brief Allocate a runtime handle of the mentioned size
     * 
     * @param targetType 
     * @param requiredSize 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void>
    AllocateRuntimeHandle(ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
                          size_t requiredSize) = 0;

    /**
     * @brief Get the Capacity Of container which holds the 
     * Runtime Handle object
     * 
     * @return ara::core::Result<size_t> 
     */
    virtual ara::core::Result<size_t> GetCapacityOfRuntimeHandle() const = 0;

    /**
     * @brief Get the Export Data From Runtime Handle object in 
     * a secured fashion as defined by the underlying implementation
     * 
     * @param exportData 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> GetExportDataFromRuntimeHandle(RuntimeObjectType& exportData) = 0;

    /**
     * @brief Get the Plain Text Data From Runtime Handle object
     * 
     * @param plainTextData 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> GetPlainTextDataFromRuntimeHandle(RuntimeObjectType& plainTextData) = 0;

    /**
     * @brief Import the data to the runtime handle. Specific
     * format might be needed for the secure import as defined
     * by the underlying implementation
     * 
     * @param importData 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> ImportToRuntimeHandle(RuntimeObjectType importData) = 0;

    /**
     * @brief Clear the obejct from the runtime handle but memory
     *  not freed
     * 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> ClearRuntimeHandle() = 0;

    /**
     * @brief Get the Data From Runtime Handle object. This will 
     * content in the format as specified during the handle creation
     * 
     * @return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType> 
     */
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
    GetDataFromRuntimeHandle() = 0;

    /**
     * @brief Duplicated the runtime data and return a new handle 
     * for the duplicated data
     * 
     * @return ara::core::Result<IRuntimeObject::Sptr>
     */
    virtual ara::core::Result<IRuntimeObject::Sptr> DuplicateRuntimeHandle() = 0;

    /**
     * @brief Copies the element from one runtime handle to the other
     * 
     * @param source 
     * @param sourceProps content properties of the source data
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> CopyFromRuntimeHandle(
        IRuntimeObject::Sptr source,
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps) = 0;

    /**
     * @brief Set the Data In Runtime Handle object
     * 
     * @param setData 
     * @return ara::core::Result<void> 
     */
    virtual ara::core::Result<void> SetDataInRuntimeHandle(RuntimeObjectType& setData) = 0;

    /**
     * @brief Get the Container Props which is the format when
     * the runtime handle was intialised
     *
     * @return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
     */
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
    GetContainerInfo() const = 0;

    /**
     * @brief Get the Container Props of the data when GetDatafromRuntimeHandle
     * is called
     *
     * @return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
     */
    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
    GetDataInfo() const = 0;

    /**
     * @brief Get the Formatted Data From Runtime Handle object.
     * The function returns the data in the requested format if 
     * available
     * 
     * @param targetFormat 
     * @return ara::core::Result<RuntimeData> 
     */
    virtual ara::core::Result<RuntimeData> GetFormattedDataFromRuntimeHandle(
        ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const = 0;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
