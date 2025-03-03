/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file   calibrationinterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for CalibrationInterface
 *
 */
#include "com/bosch/wave3/calibration/calibrationinterface_factory.h"
#include "com/bosch/wave3/calibration/calibrationinterface_skeleton.h"
#include "com/bosch/wave3/calibration/calibrationinterface_mapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_serializer.h"
#include "com/bosch/wave3/calibration/calibrationinterface_e2econfig.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2smapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

namespace com 
{
using Logger = ::com::utils::Logger;

namespace bosch 
{
using Logger = ::com::utils::Logger;

namespace wave3 
{
using Logger = ::com::utils::Logger;

namespace calibration 
{
using Logger = ::com::utils::Logger;

namespace skeleton
{

CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    CalibrationInterfaceInstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void CalibrationInterfaceSkeleton::init()
{
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::SOME_IP);
    if (CalibrationInterfaceCfg.getSomeIpProvidedServiceInstance(instanceIdContainer_[0]) == nullptr)
    {
       Logger::GetInstance().LogError()
            << "Failed to get configuration when initializing skeleton with instance ID "
            << static_cast<uint32_t>(instanceIdContainer_[0])
            << ".";
        ara::com::ComErrorDomain ComErr;
        ComErr.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
    }
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent)
    {
        std::string processName = ::pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
        for (auto itr = instanceIdContainer_.begin(); itr != instanceIdContainer_.end(); ++itr)
        {
            if (CalibrationInterfaceE2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
            {
                ara::com::ComErrorDomain ComErr;
                ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
            }
        }
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
    // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::EolCalibResult>> dp_EolCalibResultSet_data(std::make_unique<calibrationinterface_SD::Deserializer_EolCalibResultSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> adc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::move(dp_EolCalibResultSet_data), std::move( adc0up)));
    // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>> dp_SensorXxtrinsicSet_data(std::make_unique<calibrationinterface_SD::Deserializer_SensorXxtrinsicSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::move(dp_SensorXxtrinsicSet_data), std::move( adc0up)));
    // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>> dp_OnlineSensorXxtrinsicSet_data(std::make_unique<calibrationinterface_SD::Deserializer_OnlineSensorXxtrinsicSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::move(dp_OnlineSensorXxtrinsicSet_data), std::move( adc0up)));
    // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::IDeserializer<string>> dp_calibrationFileSet_data(std::make_unique<calibrationinterface_SD::Deserializer_calibrationFileSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::move(dp_calibrationFileSet_data), std::move( adc0up)));
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, CalibrationInterfaceCfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(CalibrationInterface::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

    // Create all components
    createSkeleton(CalibrationInterfaceCfg,
        this->xxtrinsic,
            "xxtrinsic",
            ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_xxtrinsic>()),
            CalibrationInterfaceE2EConfig::getProtector,
        this->onlinexxtrinsic,
            "onlinexxtrinsic",
            ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_onlinexxtrinsic>()),
            CalibrationInterfaceE2EConfig::getProtector,
        this->executerInstanceEolCalibResultSet,
            "EolCalibResultSet",
            methodQueue_,
            std::move(adc1p_EolCalibResultSet),
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultSet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceEolCalibResultGet,
            "EolCalibResultGet",
            methodQueue_,
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultGet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSensorXxtrinsicSet,
            "SensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_SensorXxtrinsicSet),
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicSet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceSensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            methodQueue_,
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicGet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceOnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_OnlineSensorXxtrinsicSet),
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicSet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceOnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            methodQueue_,
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicGet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstancecalibrationFileSet,
            "calibrationFileSet",
            methodQueue_,
            std::move(adc1p_calibrationFileSet),
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileSet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstancecalibrationFileGet,
            "calibrationFileGet",
            methodQueue_,
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileGet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector,
        this->executerInstanceprovisionDataGet,
            "provisionDataGet",
            methodQueue_,
            CalibrationInterfaceE2EConfig::getMethodChecker,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_provisionDataGet>()),
            CalibrationInterfaceE2EConfig::getMethodProtector
    );

    // Register processing functions for methods
    executerInstanceEolCalibResultSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::EolCalibResultSet, this, std::placeholders::_1  ));
    executerInstanceEolCalibResultGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::EolCalibResultGet, this ));
    executerInstanceSensorXxtrinsicSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::SensorXxtrinsicSet, this, std::placeholders::_1  ));
    executerInstanceSensorXxtrinsicGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::SensorXxtrinsicGet, this ));
    executerInstanceOnlineSensorXxtrinsicSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::OnlineSensorXxtrinsicSet, this, std::placeholders::_1  ));
    executerInstanceOnlineSensorXxtrinsicGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::OnlineSensorXxtrinsicGet, this ));
    executerInstancecalibrationFileSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::calibrationFileSet, this, std::placeholders::_1  ));
    executerInstancecalibrationFileGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::calibrationFileGet, this ));
    executerInstanceprovisionDataGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::provisionDataGet, this ));

    // Initialize all components
    BaseClass::init(this->xxtrinsic, this->onlinexxtrinsic, this->executerInstanceEolCalibResultSet, this->executerInstanceEolCalibResultGet, this->executerInstanceSensorXxtrinsicSet, this->executerInstanceSensorXxtrinsicGet, this->executerInstanceOnlineSensorXxtrinsicSet, this->executerInstanceOnlineSensorXxtrinsicGet, this->executerInstancecalibrationFileSet, this->executerInstancecalibrationFileGet, this->executerInstanceprovisionDataGet);
}

CalibrationInterfaceSkeleton::~CalibrationInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), CalibrationInterfaceCfg);

    BaseClass::deinit(this->xxtrinsic, this->onlinexxtrinsic, this->executerInstanceEolCalibResultSet, this->executerInstanceEolCalibResultGet, this->executerInstanceSensorXxtrinsicSet, this->executerInstanceSensorXxtrinsicGet, this->executerInstanceOnlineSensorXxtrinsicSet, this->executerInstanceOnlineSensorXxtrinsicGet, this->executerInstancecalibrationFileSet, this->executerInstancecalibrationFileGet, this->executerInstanceprovisionDataGet);
}

ara::core::Result<void> CalibrationInterfaceSkeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(this->xxtrinsic, this->onlinexxtrinsic, this->executerInstanceEolCalibResultSet, this->executerInstanceEolCalibResultGet, this->executerInstanceSensorXxtrinsicSet, this->executerInstanceSensorXxtrinsicGet, this->executerInstanceOnlineSensorXxtrinsicSet, this->executerInstanceOnlineSensorXxtrinsicGet, this->executerInstancecalibrationFileSet, this->executerInstancecalibrationFileGet, this->executerInstanceprovisionDataGet);
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), CalibrationInterfaceCfg);

    return ara::core::Result<void>{};
}

void CalibrationInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), CalibrationInterfaceCfg);

    BaseClass::stopOffer(this->xxtrinsic, this->onlinexxtrinsic, this->executerInstanceEolCalibResultSet, this->executerInstanceEolCalibResultGet, this->executerInstanceSensorXxtrinsicSet, this->executerInstanceSensorXxtrinsicGet, this->executerInstanceOnlineSensorXxtrinsicSet, this->executerInstanceOnlineSensorXxtrinsicGet, this->executerInstancecalibrationFileSet, this->executerInstancecalibrationFileGet, this->executerInstanceprovisionDataGet);
}

} // namespace skeleton
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
