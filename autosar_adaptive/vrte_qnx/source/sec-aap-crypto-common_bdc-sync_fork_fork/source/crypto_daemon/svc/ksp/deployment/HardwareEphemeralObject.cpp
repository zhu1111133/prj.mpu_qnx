//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "HardwareEphemeralObject.hpp"

#include "CryptoLog.hpp"
#include "DeploymentUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "providers/Entrypoint.hpp"
#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
using namespace ara::crypto;

HardwareEphemeralObject::HardwareEphemeralObject():
    mAuxiliaryDataManager(HardwareEphemeralObjectManager::GetInstance())
{
}

HardwareEphemeralObject::~HardwareEphemeralObject()
{
    if (mContent != nullptr)
    {
        LOG_INFO << "Freeing " << mContainerCapacity << " bytes of memory at address: " << mContent;
        memset(mContent, 0, mContainerCapacity);
        free(mContent);
        mContent = nullptr;
    }
    else
    {
        LOG_INFO << "Nothing to free at address: " << mContent << " bytes of memory reserved: " << mContainerCapacity;
    }

    if (mAuxiliaryDataHandle != 0U)
    {
        mAuxiliaryDataManager.DecrementReferenceCount(mAuxiliaryDataHandle);
    }
}

ara::core::Result<void> HardwareEphemeralObject::AllocateRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
    size_t requiredSize)
{
    IRuntimeObject::RuntimeHandle newMemHandle{malloc(requiredSize)};

    if (newMemHandle != nullptr)
    {
        LOG_INFO << "Allocated " << requiredSize << " of memory at address: " << newMemHandle;
        memset(newMemHandle, 0, mContainerCapacity);
        mContainerCapacity = requiredSize;
        mContainerInfo = targetType;
        mContent = newMemHandle;
        mAuxiliaryDataHandle = 0U;
        return {};
    }
    else
    {
        LOG_ERROR << "Could not allocate memory of size: " << requiredSize;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
}

ara::core::Result<size_t> HardwareEphemeralObject::GetCapacityOfRuntimeHandle() const
{
    return ara::core::Result<size_t>::FromValue(mContainerCapacity);
}

ara::core::Result<void> HardwareEphemeralObject::GetExportDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& exportData)
{
    if (mContentSize == 0U)
    {
        LOG_ERROR << "Attempt to get data from an empty container";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (ComparePropsWithSetFormat(mContentInfo,
                                  mContainerInfo,
                                  ksp::CryptoMaterialEncodingFormat::CUSTOM) &&
        mIsContentImportData)
    {
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
        exportData.Data.assign(_data.cbegin(), _data.cend());
        exportData.Props.ContainerProps = mContentInfo;
        return {};
    }

    if (mAuxiliaryDataHandle == 0U)
    {
        LOG_ERROR << "No exportable data found";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto auxiliaryDataHandler = mAuxiliaryDataManager.GetDataHandler(mAuxiliaryDataHandle);
    if (!auxiliaryDataHandler.HasValue())
    {
        LOG_ERROR << "No valid handler in handle map for: " << mAuxiliaryDataHandle;
        return ara::core::Result<void>::FromError(auxiliaryDataHandler.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto queryData = setupQueryData();
    if (!queryData.HasValue())
    {
        return ara::core::Result<void>::FromError(queryData.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto exportDataRes = auxiliaryDataHandler.Value()->ExportKey(queryData.Value());
    if (exportDataRes.HasValue())
    {
        exportData.Data = exportDataRes.Value().Data;
        exportData.Props = exportDataRes.Value().Props;
        return {};
    }
    else
    {
        LOG_ERROR << "Export key failed: " << mAuxiliaryDataHandle;
        return ara::core::Result<void>::FromError(exportDataRes.Error());
    }
}

ara::core::Result<void> HardwareEphemeralObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    if (mContentSize == 0U)
    {
        LOG_ERROR << "Attempt to get data from an empty container";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (ComparePropsWithUnEqualFormat(mContentInfo,
                                      mContainerInfo,
                                      ksp::CryptoMaterialEncodingFormat::CUSTOM))
    {
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
        plainTextData.Data.assign(_data.cbegin(), _data.cend());
        plainTextData.Props.ContainerProps = mContentInfo;
        return {};
    }

    if (mAuxiliaryDataHandle == 0U)
    {
        LOG_ERROR << "No exportable data found";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto auxiliaryDataHandler = mAuxiliaryDataManager.GetDataHandler(mAuxiliaryDataHandle);
    if (!auxiliaryDataHandler.HasValue())
    {
        LOG_ERROR << "No valid handler in handle map for: " << mAuxiliaryDataHandle;
        return ara::core::Result<void>::FromError(auxiliaryDataHandler.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto queryData = setupQueryData();
    if (!queryData.HasValue())
    {
        return ara::core::Result<void>::FromError(queryData.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto exportDataRes = auxiliaryDataHandler.Value()->GetPlainTextKey(queryData.Value());
    if (exportDataRes.HasValue())
    {
        plainTextData.Data = exportDataRes.Value().Data;
        plainTextData.Props = exportDataRes.Value().Props;
        return {};
    }
    else
    {
        LOG_ERROR << "Get Plaintext key failed: " << mAuxiliaryDataHandle;
        return ara::core::Result<void>::FromError(exportDataRes.Error());
    }
}

ara::core::Result<void>
HardwareEphemeralObject::ImportToRuntimeHandle(IRuntimeObject::RuntimeObjectType importData)
{
    if (importData.Data.size() > mContainerCapacity)
    {
        LOG_ERROR << "Insufficient capacity";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientCapacity);
    }

    if (ComparePropsWithAdditionalFormat(mContainerInfo,
                                         importData.Props.ContainerProps,
                                         ksp::CryptoMaterialEncodingFormat::CUSTOM))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto importDataRes =
            updateContainer(importData,
                            std::mem_fn(&providers::EphemeralKeyStorage::ImportToEphemeralSlot));
        if (!importDataRes.HasValue())
        {
            LOG_ERROR << "Importing Data in RuntimeHandle Failed";
            return ara::core::Result<void>::FromError(importDataRes.Error());
        }
        mIsContentImportData = true;
        return {};
    }
    else
    {
        LOG_ERROR << "Unsupported data being imported to Runtime handle";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

ara::core::Result<void> HardwareEphemeralObject::ClearRuntimeHandle()
{
    ksp::IKeyStorageProvider::CryptoObjectContainerProps resetInfo{};
    mContentInfo = resetInfo;
    mAuxiliaryDataManager.DecrementReferenceCount(mAuxiliaryDataHandle);
    memset(mContent, 0, mContainerCapacity);
    mContent = nullptr;
    mContentSize = 0U;
    mAuxiliaryDataHandle = 0U;
    mIsContentImportData = false;
    return {};
}

// Priority on the targetData
ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HardwareEphemeralObject::GetDataFromRuntimeHandle()
{
    if (mAuxiliaryDataHandle > 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto auxiliaryData = mAuxiliaryDataManager.GetData(mAuxiliaryDataHandle);
        if (auxiliaryData.HasValue())
        {
            return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::
                FromValue(auxiliaryData.Value());
        }
        else
        {
            LOG_ERROR << "No entry in handle map for: " << mAuxiliaryDataHandle;
            return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::
                FromError(auxiliaryData.Error());
        }
    }
    else if (mContentSize > 0U)
    {
        LOG_INFO << "Assigning data from the base pointer";
        ksp::IKeyStorageProvider::CryptoMaterialDataType targetData{
            static_cast<std::uint8_t*>(mContent),
            mContentSize};
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
            targetData);
    }
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<IRuntimeObject::Sptr> HardwareEphemeralObject::DuplicateRuntimeHandle()
{
    LOG_INFO << "Allocating memory of size: " << mContentSize;

    if (mContentSize > 0U)
    {
        IRuntimeObject::Sptr duplicatetHandler{std::make_shared<HardwareEphemeralObject>()};

        HardwareEphemeralObject* duplicateHandle{
            static_cast<HardwareEphemeralObject*>(duplicatetHandler.get())};

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto allocateRes = duplicateHandle->AllocateRuntimeHandle(mContainerInfo, mContentSize);
        if (allocateRes.HasValue())
        {
            duplicateHandle->mContentSize = mContentSize;
            duplicateHandle->mContentInfo = mContentInfo;
            duplicateHandle->mIsContentImportData = mIsContentImportData;
            duplicateHandle->mAuxiliaryDataHandle = mAuxiliaryDataHandle;
            memcpy(duplicateHandle->mContent, mContent, mContentSize);
            mAuxiliaryDataManager.IncrementReferenceCount(mAuxiliaryDataHandle);
        }
        else
        {
            LOG_ERROR << "Could not allocate memory of size: " << mContentSize;
            return ara::core::Result<IRuntimeObject::Sptr>::FromError(allocateRes.Error());
        }
        return ara::core::Result<IRuntimeObject::Sptr>::FromValue(duplicatetHandler);
    }
    else
    {
        LOG_ERROR << "Nothing to duplicate. Empty Element";
        return ara::core::Result<IRuntimeObject::Sptr>::FromError(
            ara::crypto::CryptoErrc::kEmptyContainer);
    }
}

ara::core::Result<void> HardwareEphemeralObject::CopyFromRuntimeHandle(
    IRuntimeObject::Sptr source,
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps)
{
    ksp::IKeyStorageProvider::CryptoObjectContainerProps props{
        source->GetContainerInfo().Value()};

    if (props.DeploymentType == mContainerInfo.DeploymentType) // Same handler class
    {
        HardwareEphemeralObject* sourceHandle{static_cast<HardwareEphemeralObject*>(source.get())};

        LOG_INFO << "Source present in the same deployment";
        // FIXME Check for Provider specific or Undefined format?
        if (ComparePropsWithAdditionalFormat(mContainerInfo, sourceHandle->mContainerInfo))
        {
            if (sourceHandle->mContentSize > mContainerCapacity)
            {
                LOG_ERROR << "Destination has insufficient capacity";
                return ara::core::Result<void>::FromError(
                    ara::crypto::CryptoErrc::kInsufficientCapacity);
            }
            mContentInfo = sourceHandle->mContentInfo;
            mContentSize = sourceHandle->mContentSize;
            mIsContentImportData = sourceHandle->mIsContentImportData;
            mAuxiliaryDataManager.DecrementReferenceCount(mAuxiliaryDataHandle);
            mAuxiliaryDataHandle = sourceHandle->mAuxiliaryDataHandle;
            mAuxiliaryDataManager.IncrementReferenceCount(mAuxiliaryDataHandle);
            memcpy(mContent, sourceHandle->mContent, sourceHandle->mContentSize);
            return {};
        }
        // FIXME Check for Provider specific or Undefined format?
        else if (ComparePropsWithAdditionalFormat(mContainerInfo, sourceHandle->mContentInfo))
        {
            IRuntimeObject::RuntimeObjectType data{};
            ara::core::Span<std::uint8_t> _data{
                static_cast<std::uint8_t*>(sourceHandle->mContent),
                sourceHandle->mContentSize};
          /*   data.Data.assign(_data.cbegin(), _data.cend());  */
			 data.Data.insert(data.Data.end(), _data.cbegin(), _data.cend()); //SEM: Changed from assign()
            data.Props = sourceProps;

            if (sourceHandle->mIsContentImportData)
            {
                return ImportToRuntimeHandle(data);
            }
            else
            {
                return SetDataInRuntimeHandle(data);
            }
        }
        else
        {
            LOG_ERROR << "Non matching content copied to the target";
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
        }
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto formattedData = source->GetFormattedDataFromRuntimeHandle(sourceProps.ContainerProps);
        if (formattedData.HasValue())
        {
            IRuntimeObject::RuntimeObjectType datatocopy{};
            datatocopy.Props = sourceProps;
            datatocopy.Data = formattedData.Value();

            if ((mContainerInfo.TargetProvider == sourceProps.ContainerProps.TargetProvider) &&
                ((mContainerInfo.Format == sourceProps.ContainerProps.Format) &&
                 (mContainerInfo.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM)))
            {
                if (datatocopy.Data.size() > mContainerCapacity)
                {
                    LOG_ERROR << "Destination has insufficient capacity";
                    return ara::core::Result<void>::FromError(
                        ara::crypto::CryptoErrc::kInsufficientCapacity);
                }

                // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                auto copyDataRes = updateContainer(
                    datatocopy,
                    std::mem_fn(&providers::EphemeralKeyStorage::CopyToEphemeralSlot));
                if (!copyDataRes.HasValue())
                {
                    LOG_ERROR << "Copying Data in RuntimeHandle Failed";
                    return ara::core::Result<void>::FromError(copyDataRes.Error());
                }
                mIsContentImportData = false;
                return {};
            }
            else
            {
                return SetDataInRuntimeHandle(datatocopy);
            }
        }
        else
        {
            LOG_ERROR << "Cannot obtain data from the source";
            return ara::core::Result<void>::FromError(formattedData.Error());
        }
    }
}

ara::core::Result<void> HardwareEphemeralObject::SetDataInRuntimeHandle(RuntimeObjectType& setData)
{
    if (setData.Data.size() > mContainerCapacity)
    {
        LOG_ERROR << "Insufficient capacity";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientCapacity);
    }

    // FIXME Check for Provider specific or Undefined format?
    if (ComparePropsWithAdditionalFormat(mContainerInfo, setData.Props.ContainerProps))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto setDataRes =
            updateContainer(setData,
                            std::mem_fn(&providers::EphemeralKeyStorage::CreateEphemeralSlot));
        if (!setDataRes.HasValue())
        {
            LOG_ERROR << "Setting Data in RuntimeHandle Failed";
            return ara::core::Result<void>::FromError(setDataRes.Error());
        }
        mIsContentImportData = false;
        LOG_INFO << "Data set in Runtime Handle";
        return {};
    }
    else
    {
        LOG_ERROR << "Unsupported data being imported to Runtime handle";
        LOG_INFO << "Target info: DeploymentType = "
                 << static_cast<uint32_t>(mContainerInfo.DeploymentType)
                 << ", Provider =" << static_cast<uint32_t>(mContainerInfo.TargetProvider)
                 << ", Format = " << static_cast<uint32_t>(mContainerInfo.Format);
        LOG_INFO << "Source info: DeploymentType = "
                 << static_cast<uint32_t>(setData.Props.ContainerProps.DeploymentType)
                 << ", Provider ="
                 << static_cast<uint32_t>(setData.Props.ContainerProps.TargetProvider)
                 << ", Format = " << static_cast<uint32_t>(setData.Props.ContainerProps.Format);

        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

// Priority on the base data
ara::core::Result<IRuntimeObject::RuntimeData>
HardwareEphemeralObject::GetFormattedDataFromRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const
{
    if ((ComparePropsWithAdditionalFormat(targetFormat, mContentInfo)) &&
        (!mIsContentImportData || (mIsContentImportData && mAuxiliaryDataHandle == 0U)))
    {
        IRuntimeObject::RuntimeData formattedData{};
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
      /*   formattedData.assign(_data.cbegin(), _data.cend()); */
		formattedData.insert(formattedData.end(), _data.cbegin(), _data.cend()); //SEM: Changed from assign() to avoid compiler warning
        return ara::core::Result<IRuntimeObject::RuntimeData>::FromValue(formattedData);
    }
    else if (mAuxiliaryDataHandle > 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto auxiliaryDataInfo = mAuxiliaryDataManager.GetDataInfo(mAuxiliaryDataHandle);
        if (!auxiliaryDataInfo.HasValue())
        {
            LOG_ERROR << "No info in handle map for: " << mAuxiliaryDataHandle;
            return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
                auxiliaryDataInfo.Error());
        }

        if (ComparePropsWithAdditionalFormat(targetFormat, auxiliaryDataInfo.Value()))
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto data = mAuxiliaryDataManager.GetData(mAuxiliaryDataHandle);
            if (data.HasValue())
            {
                IRuntimeObject::RuntimeData dataVec{data.Value().begin(), data.Value().end()};
                return ara::core::Result<IRuntimeObject::RuntimeData>::FromValue(dataVec);
            }

            else
            {
                LOG_ERROR << "Expected target data format cannot be obtained from handle";
                return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(data.Error());
            }
        }
        LOG_ERROR << "Unsupported formated expected from Runtime handle";
        return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
            ara::crypto::CryptoErrc::kIncompatibleObject);
    }
    else
    {
        LOG_ERROR << "Unsupported formated expected from Runtime handle";
        return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
            ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HardwareEphemeralObject::GetContainerInfo() const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        mContainerInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HardwareEphemeralObject::GetDataInfo() const
{
    if (mAuxiliaryDataHandle > 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto auxiliaryDataInfo = mAuxiliaryDataManager.GetDataInfo(mAuxiliaryDataHandle);
        if (!auxiliaryDataInfo.HasValue())
        {
            LOG_ERROR << "No info in handle map for: " << mAuxiliaryDataHandle;
            return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
                FromError(auxiliaryDataInfo.Error());
        }
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
            FromValue(auxiliaryDataInfo.Value());
    }
    else if (mContentSize > 0U)
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContentInfo);
    else
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContainerInfo);
}

template<typename T>
ara::core::Result<void>
HardwareEphemeralObject::updateContainer(ksp::IKeyStorageProvider::CryptoObject updateData,
                                         T updateFunc)
{
    HardwareEphemeralObjectManager::RuntimeHandlerSptr dataHandler{nullptr};
    if (mAuxiliaryDataHandle > 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto auxiliaryDataHandler = mAuxiliaryDataManager.GetDataHandler(mAuxiliaryDataHandle);
        if (auxiliaryDataHandler.HasValue())
        {
            dataHandler = auxiliaryDataHandler.Value();
        }
    }

    if (dataHandler == nullptr)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ephemeralHandler =
            mAuxiliaryDataManager.GetEphemeralKeyManager(mContainerInfo.TargetProvider);

        if (!ephemeralHandler.HasValue())
        {
            LOG_ERROR << "Cannot obtain runtime key handler for the Runtime handle";
            return ara::core::Result<void>::FromError(ephemeralHandler.Error());
        }
        dataHandler = ephemeralHandler.Value();
    }

    ksp::IKeyStorageProvider::CryptoObject slotData{};
    slotData.Props.ContainerProps = mContainerInfo;

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto updateDataResult = updateFunc(dataHandler, slotData, updateData, 0);
    if (!updateDataResult.HasValue())
    {
        LOG_ERROR << "Update data failed to Runtime handle";
        return ara::core::Result<void>::FromError(updateDataResult.Error());
    }
    ksp::IKeyStorageProvider::CryptoObject updatedSlot{updateDataResult.Value()};

    // Decrement referenc count for the existing handle
    mAuxiliaryDataManager.DecrementReferenceCount(mAuxiliaryDataHandle);
    updatedSlot.Props.ContainerProps.DeploymentType = mContainerInfo.DeploymentType;

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rtHandle = mAuxiliaryDataManager.InsertRuntimeHardwareData(updatedSlot.Data,
                                                                    updatedSlot.Props.ContainerProps,
                                                                    dataHandler);
    if (!rtHandle.HasValue())
    {
        dataHandler->Clear(updatedSlot);
        LOG_ERROR << "Cannot insert Object to Runtime handle";
        return ara::core::Result<void>::FromError(rtHandle.Error());
    }

    mAuxiliaryDataHandle = rtHandle.Value();
    memset(mContent, 0, mContainerCapacity);
    memcpy(mContent, updateData.Data.data(), updateData.Data.size());
    mContentSize = updateData.Data.size();
    mContentInfo = updateData.Props.ContainerProps;
    return {};
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>
HardwareEphemeralObject::setupQueryData()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto auxiliaryData = mAuxiliaryDataManager.GetData(mAuxiliaryDataHandle);
    if (!auxiliaryData.HasValue())
    {
        LOG_ERROR << "No data in handle map for: " << mAuxiliaryDataHandle;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
            auxiliaryData.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto auxiliaryDataInfo = mAuxiliaryDataManager.GetDataInfo(mAuxiliaryDataHandle);
    if (!auxiliaryDataInfo.HasValue())
    {
        LOG_ERROR << "No info in handle map for: " << mAuxiliaryDataHandle;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
            auxiliaryDataInfo.Error());
    }

    ksp::IKeyStorageProvider::CryptoObject queryData{};
    queryData.Props.ContainerProps = auxiliaryDataInfo.Value();
    queryData.Data.insert(queryData.Data.cbegin(),
                            auxiliaryData.Value().begin(),
                            auxiliaryData.Value().end());
    
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromValue(queryData);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
