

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
#include "com/bosch/wave3/calibration/calibrationinterface_proxy.h"
#include "com/bosch/wave3/calibration/calibrationinterface_serializer.h"
#include "com/bosch/wave3/calibration/calibrationinterface_mapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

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
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
static ::com::config::implicit::RequiredServiceInstance& GetCalibrationInterfaceRequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance CalibrationInterface_RequiredImplicitServiceInstances
    {
        &(GetCalibrationInterfaceServiceIntfCfg()),
        0U
    };
    return CalibrationInterface_RequiredImplicitServiceInstances;
}


// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode EolCalibResultSet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode EolCalibResultGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode SensorXxtrinsicSet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode SensorXxtrinsicGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode OnlineSensorXxtrinsicSet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode OnlineSensorXxtrinsicGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode calibrationFileSet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode calibrationFileGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode provisionDataGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode IMU_Calibrate_ParameterSet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode IMU_Calibrate_ParameterGet_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
CalibrationInterfaceProxy::CalibrationInterfaceProxy(const HandleType& handle): BaseClass::Proxy()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetCalibrationInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::RequiredServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(requiredInstance_) function beforehand.
        // Also the existence of a valid instance hold in *requiredInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::implicit::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
      factory.createObject(this->xxtrinsic,
          "xxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_xxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_xxtrinsic));
      factory.createObject(this->onlinexxtrinsic,
          "onlinexxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_onlinexxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_onlinexxtrinsic));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> asc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Serializer_EolCalibResultSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->EolCalibResultSet,
            "EolCalibResultSet", 
            std::move(asc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultSet_ResolveErrorCode),
            false);
        factory.createObject(this->EolCalibResultGet,
            "EolCalibResultGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_SensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->SensorXxtrinsicSet,
            "SensorXxtrinsicSet", 
            std::move(asc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->SensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->OnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet", 
            std::move(asc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->OnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Serializer_calibrationFileSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->calibrationFileSet,
            "calibrationFileSet", 
            std::move(asc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileSet_ResolveErrorCode),
            false);
        factory.createObject(this->calibrationFileGet,
            "calibrationFileGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileGet_ResolveErrorCode));
        factory.createObject(this->provisionDataGet,
            "provisionDataGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_provisionDataGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(provisionDataGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> asc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Serializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->IMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet", 
            std::move(asc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterSet_ResolveErrorCode),
            false);
        factory.createObject(this->IMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterGet_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::ipc::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
      factory.createObject(this->xxtrinsic,
          "xxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_xxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_xxtrinsic));
      factory.createObject(this->onlinexxtrinsic,
          "onlinexxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_onlinexxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_onlinexxtrinsic));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> asc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Serializer_EolCalibResultSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->EolCalibResultSet,
            "EolCalibResultSet", 
            std::move(asc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultSet_ResolveErrorCode),
            false);
        factory.createObject(this->EolCalibResultGet,
            "EolCalibResultGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_SensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->SensorXxtrinsicSet,
            "SensorXxtrinsicSet", 
            std::move(asc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->SensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->OnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet", 
            std::move(asc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->OnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Serializer_calibrationFileSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->calibrationFileSet,
            "calibrationFileSet", 
            std::move(asc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileSet_ResolveErrorCode),
            false);
        factory.createObject(this->calibrationFileGet,
            "calibrationFileGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileGet_ResolveErrorCode));
        factory.createObject(this->provisionDataGet,
            "provisionDataGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_provisionDataGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(provisionDataGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> asc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Serializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->IMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet", 
            std::move(asc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterSet_ResolveErrorCode),
            false);
        factory.createObject(this->IMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterGet_ResolveErrorCode));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto instance{*(requiredInstance.get<const ::com::config::someip::RequiredServiceInstance*>())};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
      factory.createObject(this->xxtrinsic,
          "xxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_xxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_xxtrinsic));
      factory.createObject(this->onlinexxtrinsic,
          "onlinexxtrinsic",
          ara::com::UniquePtr<::com::serializer::IDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_onlinexxtrinsic>(settings)),
		      std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventDeserializer_CalibrationInterface_onlinexxtrinsic));
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> asc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Serializer_EolCalibResultSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->EolCalibResultSet,
            "EolCalibResultSet", 
            std::move(asc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultSet_ResolveErrorCode),
            false);
        factory.createObject(this->EolCalibResultGet,
            "EolCalibResultGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_EolCalibResultGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(EolCalibResultGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_SensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->SensorXxtrinsicSet,
            "SensorXxtrinsicSet", 
            std::move(asc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->SensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(SensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> asc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->OnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet", 
            std::move(asc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicSet_ResolveErrorCode),
            false);
        factory.createObject(this->OnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(OnlineSensorXxtrinsicGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, string>> asc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Serializer_calibrationFileSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->calibrationFileSet,
            "calibrationFileSet", 
            std::move(asc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileSet_ResolveErrorCode),
            false);
        factory.createObject(this->calibrationFileGet,
            "calibrationFileGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_calibrationFileGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(calibrationFileGet_ResolveErrorCode));
        factory.createObject(this->provisionDataGet,
            "provisionDataGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_provisionDataGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(provisionDataGet_ResolveErrorCode));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> asc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Serializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(asc0up)));
        factory.createObject(this->IMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet", 
            std::move(asc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterSet_ResolveErrorCode),
            false);
        factory.createObject(this->IMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            ara::com::UniquePtr<::com::serializer::IDeserializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Deserializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(IMU_Calibrate_ParameterGet_ResolveErrorCode));
        break;
    }
    default:;
    }

    BaseClass::initComponent(this->xxtrinsic);
    BaseClass::initComponent(this->onlinexxtrinsic);
    BaseClass::initComponent(this->EolCalibResultSet);
    BaseClass::initComponent(this->EolCalibResultGet);
    BaseClass::initComponent(this->SensorXxtrinsicSet);
    BaseClass::initComponent(this->SensorXxtrinsicGet);
    BaseClass::initComponent(this->OnlineSensorXxtrinsicSet);
    BaseClass::initComponent(this->OnlineSensorXxtrinsicGet);
    BaseClass::initComponent(this->calibrationFileSet);
    BaseClass::initComponent(this->calibrationFileGet);
    BaseClass::initComponent(this->provisionDataGet);
    BaseClass::initComponent(this->IMU_Calibrate_ParameterSet);
    BaseClass::initComponent(this->IMU_Calibrate_ParameterGet);
}

CalibrationInterfaceProxy::~CalibrationInterfaceProxy()
{
    BaseClass::deinitComponent(this->xxtrinsic);
    BaseClass::deinitComponent(this->onlinexxtrinsic);
    BaseClass::deinitComponent(this->EolCalibResultSet);
    BaseClass::deinitComponent(this->EolCalibResultGet);
    BaseClass::deinitComponent(this->SensorXxtrinsicSet);
    BaseClass::deinitComponent(this->SensorXxtrinsicGet);
    BaseClass::deinitComponent(this->OnlineSensorXxtrinsicSet);
    BaseClass::deinitComponent(this->OnlineSensorXxtrinsicGet);
    BaseClass::deinitComponent(this->calibrationFileSet);
    BaseClass::deinitComponent(this->calibrationFileGet);
    BaseClass::deinitComponent(this->provisionDataGet);
    BaseClass::deinitComponent(this->IMU_Calibrate_ParameterSet);
    BaseClass::deinitComponent(this->IMU_Calibrate_ParameterGet);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

ara::core::Result<ara::com::ServiceHandleContainer<CalibrationInterfaceProxy::HandleType>>
CalibrationInterfaceProxy::FindService(ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetCalibrationInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

ara::core::Result<ara::com::ServiceHandleContainer<CalibrationInterfaceProxy::HandleType>>
CalibrationInterfaceProxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "com.bosch.wave3.calibration.CalibrationInterface");
}

ara::core::Result<ara::com::FindServiceHandle> CalibrationInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{GetCalibrationInterfaceRequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

ara::core::Result<ara::com::FindServiceHandle> CalibrationInterfaceProxy::StartFindService(
    ara::com::FindServiceHandler<CalibrationInterfaceProxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "com.bosch.wave3.calibration.CalibrationInterface");
}

} // namespace proxy
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
