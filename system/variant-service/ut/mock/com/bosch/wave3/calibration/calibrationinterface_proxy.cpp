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
 * \\file   calibrationinterface_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for CalibrationInterface
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "com/bosch/wave3/calibration/calibrationinterface_factory.h"
#include "com/bosch/wave3/calibration/calibrationinterface_proxy.h"
#include "com/bosch/wave3/calibration/calibrationinterface_serializer.h"
#include "com/bosch/wave3/calibration/calibrationinterface_mapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_e2econfig.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2smapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2sserializer.h"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace calibration 
{
namespace proxy
{

CalibrationInterfaceProxy::CalibrationInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
    // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::EolCalibResult>> sp_EolCalibResultSet_data(std::make_unique<calibrationinterface_SD::Serializer_EolCalibResultSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> asc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::move(sp_EolCalibResultSet_data), std::move( asc0up)));
    // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>> sp_SensorXxtrinsicSet_data(std::make_unique<calibrationinterface_SD::Serializer_SensorXxtrinsicSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::move(sp_SensorXxtrinsicSet_data), std::move( asc0up)));
    // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>> sp_OnlineSensorXxtrinsicSet_data(std::make_unique<calibrationinterface_SD::Serializer_OnlineSensorXxtrinsicSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::move(sp_OnlineSensorXxtrinsicSet_data), std::move( asc0up)));
    // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    ara::com::UniquePtr<::com::serializer::ISerializer<string>> sp_calibrationFileSet_data(std::make_unique<calibrationinterface_SD::Serializer_calibrationFileSet_data>());
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::move(sp_calibrationFileSet_data), std::move( asc0up)));

    // Create all components
    this->createProxy(handle, CalibrationInterfaceCfg,
        this->xxtrinsic,
            "xxtrinsic",
            ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_xxtrinsic>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(CalibrationInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "xxtrinsic")),
        this->onlinexxtrinsic,
            "onlinexxtrinsic",
            ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_onlinexxtrinsic>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(CalibrationInterfaceE2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "onlinexxtrinsic")),
        this->EolCalibResultSet,
            "EolCalibResultSet", std::move(asc1p_EolCalibResultSet), CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultSet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->EolCalibResultGet,
            "EolCalibResultGet", CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultGet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->SensorXxtrinsicSet,
            "SensorXxtrinsicSet", std::move(asc1p_SensorXxtrinsicSet), CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicSet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->SensorXxtrinsicGet,
            "SensorXxtrinsicGet", CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicGet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->OnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet", std::move(asc1p_OnlineSensorXxtrinsicSet), CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicSet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->OnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet", CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicGet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->calibrationFileSet,
            "calibrationFileSet", std::move(asc1p_calibrationFileSet), CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileSet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->calibrationFileGet,
            "calibrationFileGet", CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileGet>()),CalibrationInterfaceE2EConfig::getMethodChecker,
        this->provisionDataGet,
            "provisionDataGet", CalibrationInterfaceE2EConfig::getMethodProtector, ara::com::UniquePtr<::com::serializer::IDeserializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_provisionDataGet>()),CalibrationInterfaceE2EConfig::getMethodChecker
    );

    // Initialize all components
    BaseClass::init(this->xxtrinsic, this->onlinexxtrinsic, this->EolCalibResultSet, this->EolCalibResultGet, this->SensorXxtrinsicSet, this->SensorXxtrinsicGet, this->OnlineSensorXxtrinsicSet, this->OnlineSensorXxtrinsicGet, this->calibrationFileSet, this->calibrationFileGet, this->provisionDataGet);
}

CalibrationInterfaceProxy::~CalibrationInterfaceProxy()
{
    BaseClass::deinit(this->xxtrinsic, this->onlinexxtrinsic, this->EolCalibResultSet, this->EolCalibResultGet, this->SensorXxtrinsicSet, this->SensorXxtrinsicGet, this->OnlineSensorXxtrinsicSet, this->OnlineSensorXxtrinsicGet, this->calibrationFileSet, this->calibrationFileGet, this->provisionDataGet);
}

ara::core::Result<ara::com::ServiceHandleContainer<CalibrationInterfaceProxy::HandleType>>
CalibrationInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::SOME_IP);
    return ::com::sd::Runtime::GetInstance().findService(instance, CalibrationInterfaceCfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<CalibrationInterfaceProxy::HandleType>>
CalibrationInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    CalibrationInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, CalibrationInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> CalibrationInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::SOME_IP);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, CalibrationInterfaceCfg);
}

ara::core::Result<ara::com::FindServiceHandle> CalibrationInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    CalibrationInterfaceInstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, CalibrationInterfaceCfg);
}

} // namespace proxy
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
