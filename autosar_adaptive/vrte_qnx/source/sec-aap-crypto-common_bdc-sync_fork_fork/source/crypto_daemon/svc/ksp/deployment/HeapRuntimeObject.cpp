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

#include "HeapRuntimeObject.hpp"
#include "CryptoLog.hpp"
#include "DeploymentUtil.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
HeapRuntimeObject::~HeapRuntimeObject()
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
}

ara::core::Result<void> HeapRuntimeObject::AllocateRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetType,
    size_t requiredSize)
{
    IRuntimeObject::RuntimeHandle newMemHandle{malloc(requiredSize)};

    if (newMemHandle != nullptr)
    {
        LOG_INFO << "Allocated " << requiredSize << " of memory at address: " << newMemHandle;
        memset(newMemHandle, 0, requiredSize);
        mContainerCapacity = requiredSize;
        mContainerInfo = targetType;
        mContent = newMemHandle;
        return {};
    }
    else
    {
        LOG_ERROR << "Could not allocate memory of required size: " << requiredSize;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
}

ara::core::Result<size_t> HeapRuntimeObject::GetCapacityOfRuntimeHandle() const
{
    return ara::core::Result<size_t>::FromValue(mContainerCapacity);
}

ara::core::Result<void>
HeapRuntimeObject::GetExportDataFromRuntimeHandle(IRuntimeObject::RuntimeObjectType& exportData)
{
    if (mContentSize == 0U)
    {
        LOG_ERROR << "Attempt to get data from an empty container";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (ComparePropsWithAdditionalFormat(mContainerInfo, mContentInfo))
    {
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
        exportData.Data.assign(_data.cbegin(), _data.cend());
        exportData.Props.ContainerProps = mContentInfo;
        return {};
    }
    else
    {
        LOG_ERROR << "No data found";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

ara::core::Result<void> HeapRuntimeObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    return GetExportDataFromRuntimeHandle(plainTextData);
}

ara::core::Result<void> HeapRuntimeObject::ImportToRuntimeHandle(RuntimeObjectType importData)
{
    // Import data is similar to Set data for HeapRuntimeObject
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto impRes = SetDataInRuntimeHandle(importData);
    if (impRes.HasValue())
    {
        mIsContentImportData = true;
        return {};
    }
    return impRes;
}

ara::core::Result<void> HeapRuntimeObject::ClearRuntimeHandle()
{
    ksp::IKeyStorageProvider::CryptoObjectContainerProps resetInfo{};
    mContentInfo = resetInfo;

    memset(mContent, 0, mContainerCapacity);
    mContentSize = 0U;
    mIsContentImportData = false;

    return {};
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HeapRuntimeObject::GetDataFromRuntimeHandle()
{
    if (mContentSize > 0U)
    {
        LOG_INFO << "Assigning data from the base pointer: " << mContent;
        ksp::IKeyStorageProvider::CryptoMaterialDataType _data{
            static_cast<std::uint8_t*>(mContent),
            mContentSize};
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
            _data);
    }
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
        ara::crypto::CryptoErrc::kEmptyContainer);
}

ara::core::Result<IRuntimeObject::Sptr> HeapRuntimeObject::DuplicateRuntimeHandle()
{
    IRuntimeObject::Sptr duplicatetHandler{std::make_shared<HeapRuntimeObject>()};

    HeapRuntimeObject* duplicateHandle{static_cast<HeapRuntimeObject*>(duplicatetHandler.get())};

    if (mContentSize > 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto allocateRes = duplicateHandle->AllocateRuntimeHandle(mContainerInfo, mContentSize);
        if (allocateRes.HasValue())
        {
            duplicateHandle->mContentSize = mContentSize;
            duplicateHandle->mContentInfo = mContentInfo;
            duplicateHandle->mIsContentImportData = mIsContentImportData;
            memcpy(duplicateHandle->mContent, mContent, mContentSize);
        }
        else
        {
            LOG_ERROR << "Could not allocate memory of size: " << mContentSize;
            return ara::core::Result<IRuntimeObject::Sptr>::FromError(allocateRes.Error());
        }
    }
    else
    {
        LOG_ERROR << "Could not duplicate object. No data stored";
        return ara::core::Result<IRuntimeObject::Sptr>::FromError(
            ara::crypto::CryptoErrc::kEmptyContainer);
    }
    return ara::core::Result<IRuntimeObject::Sptr>::FromValue(duplicatetHandler);
}

ara::core::Result<void> HeapRuntimeObject::CopyFromRuntimeHandle(
    IRuntimeObject::Sptr source,
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps)
{
    ksp::IKeyStorageProvider::CryptoObjectContainerProps props{source->GetContainerInfo().Value()};

    if (props.DeploymentType == mContainerInfo.DeploymentType) // Same handler class
    {
        HeapRuntimeObject* sourceHandle{static_cast<HeapRuntimeObject*>(source.get())};

        LOG_INFO << "Source present in the same deployment";
        if (ComparePropsWithAdditionalFormat(mContainerInfo, sourceHandle->mContainerInfo))
        {
            LOG_INFO << "Source and Destination container equal";
            if (sourceHandle->mContentSize > mContainerCapacity)
            {
                LOG_ERROR << "Destination has insufficient capacity";
                return ara::core::Result<void>::FromError(
                    ara::crypto::CryptoErrc::kInsufficientCapacity);
            }
            mContentInfo = sourceHandle->mContentInfo;
            mContentSize = sourceHandle->mContentSize;
            mIsContentImportData = sourceHandle->mIsContentImportData;
            memset(mContent, 0, mContainerCapacity);
            memcpy(mContent, sourceHandle->mContent, sourceHandle->mContentSize);
            return {};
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
            datatocopy.Props.ContainerProps.DeploymentType = mContainerInfo.DeploymentType;
            return SetDataInRuntimeHandle(datatocopy);
        }
        else
        {
            LOG_ERROR << "Cannot obtain data from the source";
            return ara::core::Result<void>::FromError(formattedData.Error());
        }
    }
}

ara::core::Result<void> HeapRuntimeObject::SetDataInRuntimeHandle(RuntimeObjectType& setData)
{
    if (setData.Data.size() > mContainerCapacity)
    {
        LOG_ERROR << "Insufficient capacity";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientCapacity);
    }

    if (ComparePropsWithAdditionalFormat(mContainerInfo, setData.Props.ContainerProps))
    {
        mContentInfo = setData.Props.ContainerProps;
        memset(mContent, 0, mContainerCapacity);
        memcpy(mContent, setData.Data.data(), setData.Data.size());
        mContentSize = setData.Data.size();
        mIsContentImportData = false;
        // LOG_INFO <<"Data set in Runtime Object");
        return {};
    }
    else
    {
        LOG_ERROR << "Unsupported data being set to Runtime Object";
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
HeapRuntimeObject::GetFormattedDataFromRuntimeHandle(
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetFormat) const
{
    if ((ComparePropsWithAdditionalFormat(targetFormat, mContentInfo)) && (!mIsContentImportData))
    {
        IRuntimeObject::RuntimeData formattedData{};
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
        /* formattedData.assign(_data.cbegin(), _data.cend());  */
		formattedData.insert(formattedData.end(), _data.cbegin(), _data.cend()); //SEM: Changed from assign()
        return ara::core::Result<IRuntimeObject::RuntimeData>::FromValue(formattedData);
    }
    else
    {
        LOG_ERROR << "Unsupported formated expected from Runtime handle";
        return ara::core::Result<IRuntimeObject::RuntimeData>::FromError(
            ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HeapRuntimeObject::GetContainerInfo() const
{
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        mContainerInfo);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
HeapRuntimeObject::GetDataInfo() const
{
    if (mContentSize > 0U)
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContentInfo);
    else
        return ara::core::Result<
            ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(mContainerInfo);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
