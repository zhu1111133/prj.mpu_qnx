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

#include "HardwareRuntimeObject.hpp"
#include "CryptoLog.hpp"
#include "DeploymentUtil.hpp"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "providers/Entrypoint.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
using namespace ara::crypto;

HardwareRuntimeObject::HardwareRuntimeObject() = default;

HardwareRuntimeObject::~HardwareRuntimeObject()
{
    LOG_INFO << "Hardware Memory Manager Destroyed";
}

ara::core::Result<void> HardwareRuntimeObject::GetExportDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& exportData)
{
    if (mContentSize == 0U)
    {
        LOG_ERROR << "Attempt to get data from an empty container";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (ComparePropsWithSetFormat(mContentInfo,
                                  mContainerInfo,
                                  ksp::CryptoMaterialEncodingFormat::CUSTOM))
    {
        if (mIsContentImportData)
        {
            ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
            exportData.Data.assign(_data.cbegin(), _data.cend());
            exportData.Props.ContainerProps = mContentInfo;
            return {};
        }
        else
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto exportKeyRet =
                getDataFromProvider(exportData,
                                    std::mem_fn(&providers::PersistentKeyStorage::ExportKey));
            if (!exportKeyRet.HasValue())
            {
                LOG_ERROR << "Export Key failed";
            }
            return exportKeyRet;
        }
    }
    else
    {
        LOG_ERROR << "No exportable data found in the Object";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

ara::core::Result<void> HardwareRuntimeObject::GetPlainTextDataFromRuntimeHandle(
    IRuntimeObject::RuntimeObjectType& plainTextData)
{
    if (mContentSize == 0U)
    {
        LOG_ERROR << "Attempt to get data from an empty container";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if ((mContentInfo.DeploymentType == mContainerInfo.DeploymentType) &&
         (mContentInfo.TargetProvider == mContainerInfo.TargetProvider) &&
         isPlainTextEncodingFormats(mContentInfo))
    {
        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
        plainTextData.Data.assign(_data.cbegin(), _data.cend());
        plainTextData.Props.ContainerProps = mContentInfo;
        return {};
    }
    else if (ComparePropsWithSetFormat(mContentInfo,
                                       mContainerInfo,
                                       ksp::CryptoMaterialEncodingFormat::CUSTOM))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto plaintextRet =
            getDataFromProvider(plainTextData,
                                std::mem_fn(&providers::PersistentKeyStorage::GetPlainTextKey));
        if (!plaintextRet.HasValue())
        {
            LOG_ERROR << "Getting plaintext Key failed";
        }
        return plaintextRet;
    }
    else
    {
        LOG_ERROR << "No exportable data found in the Object";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }
}

providers::PersistentKeyStorage::Uptr HardwareRuntimeObject::getPersistentKeyManagerProvider(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto factory = providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(provider);
    if (factory == nullptr)
    {
        LOG_ERROR << "No provider factory found for provider :  "
                  << static_cast<unsigned int>(provider);
        return nullptr;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyManager = factory->CreatePersistentKeyStorage();
    if (keyManager == nullptr)
    {
        LOG_ERROR << "No key Manager available found for the HW provider :  "
                  << static_cast<unsigned int>(provider);
        return nullptr;
    }

    return keyManager;
}

template<typename T>
ara::core::Result<void> HardwareRuntimeObject::getDataFromProvider(RuntimeObjectType& data, T func)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    // coverity[autosar_cpp14_a18_5_8_violation] Objects that do not outlive a function shall have automatic storage duration.  
    auto keyManager = getPersistentKeyManagerProvider(mContentInfo.TargetProvider);
    if (keyManager != nullptr)
    {
        ksp::IKeyStorageProvider::CryptoObject slotInfo{};

        ara::core::Span<std::uint8_t> _data{static_cast<std::uint8_t*>(mContent), mContentSize};
       /*  slotInfo.Data.assign(_data.cbegin(), _data.cend()); */
		slotInfo.Data.insert(slotInfo.Data.end(), _data.cbegin(), _data.cend()); //SEM: Changed from assign() to avoid compiler warning
        slotInfo.Props = data.Props;
        slotInfo.Props.PayLoadSize = mContentSize;
        slotInfo.Props.ContainerProps = mContentInfo;

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto getDataRet = func(keyManager, slotInfo);
        if (getDataRet.HasValue())
        {
            data.Data = getDataRet.Value().Data;
            data.Props = getDataRet.Value().Props;
            return {};
        }
        else
        {
            LOG_ERROR << "Getting data failed from the Object";
            return ara::core::Result<void>::FromError(getDataRet.Error());
        }
    }
    else
    {
        LOG_ERROR << "No PersistantKeyStore obtained. Getting data failed from the Object";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    }
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
