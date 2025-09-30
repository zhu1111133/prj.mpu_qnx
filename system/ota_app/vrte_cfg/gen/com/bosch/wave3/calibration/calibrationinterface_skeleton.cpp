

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
#include "com/bosch/wave3/calibration/calibrationinterface_skeleton.h"
#include "com/bosch/wave3/calibration/calibrationinterface_mapping.h"
#include "com/bosch/wave3/calibration/calibrationinterface_serializer.h"
#include "com/bosch/wave3/calibration/calibrationinterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace calibration 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetCalibrationInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance CalibrationInterface_ProvidedImplicitServiceInstances
    {
        &(GetCalibrationInterfaceServiceIntfCfg()),
        0U
    };
    return CalibrationInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for EolCalibResultSet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_EolCalibResultSet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for EolCalibResultGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_EolCalibResultGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SensorXxtrinsicSet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SensorXxtrinsicSet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for SensorXxtrinsicGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SensorXxtrinsicGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for OnlineSensorXxtrinsicSet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_OnlineSensorXxtrinsicSet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for OnlineSensorXxtrinsicGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_OnlineSensorXxtrinsicGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for calibrationFileSet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_calibrationFileSet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for calibrationFileGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_calibrationFileGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for provisionDataGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_provisionDataGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for IMU_Calibrate_ParameterSet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_IMU_Calibrate_ParameterSet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

// Method to check for unmodelled application error codes for IMU_Calibrate_ParameterGet
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_IMU_Calibrate_ParameterGet(ara::core::ErrorCode code){
    std::array<ara::core::ErrorCode, 0> knownErrors{
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}


CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

CalibrationInterfaceSkeleton::CalibrationInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void CalibrationInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetCalibrationInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for CalibrationInterface Skeleton not configured."}
            .c_str()
        );
    }

    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    auto result{::com::sd::Runtime::GetInstance().registerSkeleton(providedInstance_)};
    if (!result.HasValue())
    {
      auto error{result.Error()};
      Logger::GetInstance().LogError() << "Error during Skeleton registration: " << error.Message();
      // keyword-check-suppress
      error.ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(providedInstance_.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        factory.createObject(this->xxtrinsic, 
                "xxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_xxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_xxtrinsic));
        factory.createObject(this->onlinexxtrinsic, 
                "onlinexxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_onlinexxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_onlinexxtrinsic));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> adc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Deserializer_EolCalibResultSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEolCalibResultSet,
            "EolCalibResultSet",
            methodQueue_,
            std::move(adc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultSet));
        factory.createObject(this->executerInstanceEolCalibResultGet,
            "EolCalibResultGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultGet));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_SensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSensorXxtrinsicSet,
            "SensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicSet));
        factory.createObject(this->executerInstanceSensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicSet));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Deserializer_calibrationFileSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancecalibrationFileSet,
            "calibrationFileSet",
            methodQueue_,
            std::move(adc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileSet));
        factory.createObject(this->executerInstancecalibrationFileGet,
            "calibrationFileGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileGet));
        factory.createObject(this->executerInstanceprovisionDataGet,
            "provisionDataGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_provisionDataGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_provisionDataGet));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> adc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Deserializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet",
            methodQueue_,
            std::move(adc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterSet));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterGet));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        factory.createObject(this->xxtrinsic, 
                "xxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_xxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_xxtrinsic));
        factory.createObject(this->onlinexxtrinsic, 
                "onlinexxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_onlinexxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_onlinexxtrinsic));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> adc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Deserializer_EolCalibResultSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEolCalibResultSet,
            "EolCalibResultSet",
            methodQueue_,
            std::move(adc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultSet));
        factory.createObject(this->executerInstanceEolCalibResultGet,
            "EolCalibResultGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultGet));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_SensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSensorXxtrinsicSet,
            "SensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicSet));
        factory.createObject(this->executerInstanceSensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicSet));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Deserializer_calibrationFileSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancecalibrationFileSet,
            "calibrationFileSet",
            methodQueue_,
            std::move(adc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileSet));
        factory.createObject(this->executerInstancecalibrationFileGet,
            "calibrationFileGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileGet));
        factory.createObject(this->executerInstanceprovisionDataGet,
            "provisionDataGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_provisionDataGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_provisionDataGet));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> adc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Deserializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet",
            methodQueue_,
            std::move(adc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterSet));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterGet));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = calibrationinterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        factory.createObject(this->xxtrinsic, 
                "xxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_xxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_xxtrinsic));
        factory.createObject(this->onlinexxtrinsic, 
                "onlinexxtrinsic", 
                ara::com::UniquePtr<::com::serializer::ISerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Serializer_onlinexxtrinsic>(settings)), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<com::bosch::wave3::calibration::SensorXxtrinsic>>(::com::InstanceId)>(getS2SEventSerializer_CalibrationInterface_onlinexxtrinsic));
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for CalibrationInterface EolCalibResultSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>> adc1p_EolCalibResultSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::EolCalibResult>>(std::make_unique<calibrationinterface_SD::Deserializer_EolCalibResultSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEolCalibResultSet,
            "EolCalibResultSet",
            methodQueue_,
            std::move(adc1p_EolCalibResultSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultSet));
        factory.createObject(this->executerInstanceEolCalibResultGet,
            "EolCalibResultGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEolCalibResultGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_EolCalibResultGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EolCalibResultGet));
        // (de-)serializers and carriers for CalibrationInterface SensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_SensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_SensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSensorXxtrinsicSet,
            "SensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_SensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicSet));
        factory.createObject(this->executerInstanceSensorXxtrinsicGet,
            "SensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_SensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface OnlineSensorXxtrinsicSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>> adc1p_OnlineSensorXxtrinsicSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::SensorXxtrinsic>>(std::make_unique<calibrationinterface_SD::Deserializer_OnlineSensorXxtrinsicSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicSet,
            "OnlineSensorXxtrinsicSet",
            methodQueue_,
            std::move(adc1p_OnlineSensorXxtrinsicSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicSet));
        factory.createObject(this->executerInstanceOnlineSensorXxtrinsicGet,
            "OnlineSensorXxtrinsicGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputOnlineSensorXxtrinsicGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_OnlineSensorXxtrinsicGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_OnlineSensorXxtrinsicGet));
        // (de-)serializers and carriers for CalibrationInterface calibrationFileSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_calibrationFileSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<calibrationinterface_SD::Deserializer_calibrationFileSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstancecalibrationFileSet,
            "calibrationFileSet",
            methodQueue_,
            std::move(adc1p_calibrationFileSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileSet));
        factory.createObject(this->executerInstancecalibrationFileGet,
            "calibrationFileGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputcalibrationFileGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_calibrationFileGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_calibrationFileGet));
        factory.createObject(this->executerInstanceprovisionDataGet,
            "provisionDataGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputprovisionDataGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_provisionDataGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_provisionDataGet));
        // (de-)serializers and carriers for CalibrationInterface IMU_Calibrate_ParameterSet
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>> adc1p_IMU_Calibrate_ParameterSet(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, com::bosch::wave3::calibration::IMU_Calibrate_Parameter>>(std::make_unique<calibrationinterface_SD::Deserializer_IMU_Calibrate_ParameterSet_data>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterSet,
            "IMU_Calibrate_ParameterSet",
            methodQueue_,
            std::move(adc1p_IMU_Calibrate_ParameterSet),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterSet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterSet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterSet));
        factory.createObject(this->executerInstanceIMU_Calibrate_ParameterGet,
            "IMU_Calibrate_ParameterGet",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputIMU_Calibrate_ParameterGet>>(std::make_unique<calibrationinterface_SD::Serializer_Output_IMU_Calibrate_ParameterGet>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_IMU_Calibrate_ParameterGet));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceEolCalibResultSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::EolCalibResultSet, this, std::placeholders::_1));
    executerInstanceEolCalibResultGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::EolCalibResultGet, this));
    executerInstanceSensorXxtrinsicSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::SensorXxtrinsicSet, this, std::placeholders::_1));
    executerInstanceSensorXxtrinsicGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::SensorXxtrinsicGet, this));
    executerInstanceOnlineSensorXxtrinsicSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::OnlineSensorXxtrinsicSet, this, std::placeholders::_1));
    executerInstanceOnlineSensorXxtrinsicGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::OnlineSensorXxtrinsicGet, this));
    executerInstancecalibrationFileSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::calibrationFileSet, this, std::placeholders::_1));
    executerInstancecalibrationFileGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::calibrationFileGet, this));
    executerInstanceprovisionDataGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::provisionDataGet, this));
    executerInstanceIMU_Calibrate_ParameterSet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::IMU_Calibrate_ParameterSet, this, std::placeholders::_1));
    executerInstanceIMU_Calibrate_ParameterGet.RegisterProcessingFunction(std::bind(&CalibrationInterfaceSkeleton::IMU_Calibrate_ParameterGet, this));

    // Initialize all components
    BaseClass::initComponent(this->xxtrinsic);
    BaseClass::initComponent(this->onlinexxtrinsic);
    BaseClass::initComponent(this->executerInstanceEolCalibResultSet);
    BaseClass::initComponent(this->executerInstanceEolCalibResultGet);
    BaseClass::initComponent(this->executerInstanceSensorXxtrinsicSet);
    BaseClass::initComponent(this->executerInstanceSensorXxtrinsicGet);
    BaseClass::initComponent(this->executerInstanceOnlineSensorXxtrinsicSet);
    BaseClass::initComponent(this->executerInstanceOnlineSensorXxtrinsicGet);
    BaseClass::initComponent(this->executerInstancecalibrationFileSet);
    BaseClass::initComponent(this->executerInstancecalibrationFileGet);
    BaseClass::initComponent(this->executerInstanceprovisionDataGet);
    BaseClass::initComponent(this->executerInstanceIMU_Calibrate_ParameterSet);
    BaseClass::initComponent(this->executerInstanceIMU_Calibrate_ParameterGet);
}

CalibrationInterfaceSkeleton::~CalibrationInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->xxtrinsic);
    BaseClass::deinitComponent(this->onlinexxtrinsic);
    BaseClass::deinitComponent(this->executerInstanceEolCalibResultSet);
    BaseClass::deinitComponent(this->executerInstanceEolCalibResultGet);
    BaseClass::deinitComponent(this->executerInstanceSensorXxtrinsicSet);
    BaseClass::deinitComponent(this->executerInstanceSensorXxtrinsicGet);
    BaseClass::deinitComponent(this->executerInstanceOnlineSensorXxtrinsicSet);
    BaseClass::deinitComponent(this->executerInstanceOnlineSensorXxtrinsicGet);
    BaseClass::deinitComponent(this->executerInstancecalibrationFileSet);
    BaseClass::deinitComponent(this->executerInstancecalibrationFileGet);
    BaseClass::deinitComponent(this->executerInstanceprovisionDataGet);
    BaseClass::deinitComponent(this->executerInstanceIMU_Calibrate_ParameterSet);
    BaseClass::deinitComponent(this->executerInstanceIMU_Calibrate_ParameterGet);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> CalibrationInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->xxtrinsic)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->onlinexxtrinsic)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceEolCalibResultSet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceEolCalibResultGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSensorXxtrinsicSet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSensorXxtrinsicGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceOnlineSensorXxtrinsicSet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceOnlineSensorXxtrinsicGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancecalibrationFileSet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancecalibrationFileGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceprovisionDataGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceIMU_Calibrate_ParameterSet)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceIMU_Calibrate_ParameterGet)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void CalibrationInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->xxtrinsic);
    BaseClass::stopOfferComponent(this->onlinexxtrinsic);
    BaseClass::stopOfferComponent(this->executerInstanceEolCalibResultSet);
    BaseClass::stopOfferComponent(this->executerInstanceEolCalibResultGet);
    BaseClass::stopOfferComponent(this->executerInstanceSensorXxtrinsicSet);
    BaseClass::stopOfferComponent(this->executerInstanceSensorXxtrinsicGet);
    BaseClass::stopOfferComponent(this->executerInstanceOnlineSensorXxtrinsicSet);
    BaseClass::stopOfferComponent(this->executerInstanceOnlineSensorXxtrinsicGet);
    BaseClass::stopOfferComponent(this->executerInstancecalibrationFileSet);
    BaseClass::stopOfferComponent(this->executerInstancecalibrationFileGet);
    BaseClass::stopOfferComponent(this->executerInstanceprovisionDataGet);
    BaseClass::stopOfferComponent(this->executerInstanceIMU_Calibrate_ParameterSet);
    BaseClass::stopOfferComponent(this->executerInstanceIMU_Calibrate_ParameterGet);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace calibration
} // namespace wave3
} // namespace bosch
} // namespace com
