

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
 * \\file   dvdiagcmd_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for DvDiagCmd
 *
 */
#include "com/bosch/wave3/dvdiag/dvdiagcmd_skeleton.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_mapping.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_serializer.h"
#include "com/bosch/wave3/dvdiag/dvdiagcmd_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace dvdiag 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetDvDiagCmdProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance DvDiagCmd_ProvidedImplicitServiceInstances
    {
        &(GetDvDiagCmdServiceIntfCfg()),
        0U
    };
    return DvDiagCmd_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for SetLedState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetLedState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetLedState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetLedState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SlayCamera
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SlayCamera(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetCameraTestPattern
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetCameraTestPattern(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for ShowCameraOnDisplay
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ShowCameraOnDisplay(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DumpCameraYuv
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DumpCameraYuv(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for PullCameraYuv
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_PullCameraYuv(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DeleteCameraYuv
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DeleteCameraYuv(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for CombineAllCamerasToDisplay
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_CombineAllCamerasToDisplay(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for CombineCameraGroupToDisplay
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_CombineCameraGroupToDisplay(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for StopCameraPreview
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_StopCameraPreview(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for RequestDumpResult
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_RequestDumpResult(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetDisplayTestPattern
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetDisplayTestPattern(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssPpsinStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssPpsinStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssAvailableSatellites
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssAvailableSatellites(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssBand
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssBand(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssPositionInfo
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssPositionInfo(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssGyro
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssGyro(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GnssAccele
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GnssAccele(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for HsmStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_HsmStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetVlan69Ip
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetVlan69Ip(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPocStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPocStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetCpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetCpuLoad(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for StopCpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_StopCpuLoad(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetGpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetGpuLoad(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for StopGpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_StopGpuLoad(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetBpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetBpuLoad(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for StopBpuLoad
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_StopBpuLoad(ara::core::ErrorCode code){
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


DvDiagCmdSkeleton::DvDiagCmdSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

DvDiagCmdSkeleton::DvDiagCmdSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

DvDiagCmdSkeleton::DvDiagCmdSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void DvDiagCmdSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetDvDiagCmdProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for DvDiagCmd Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>> adc1p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>> adc2p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_id>(settings), std::move(adc1p_SetLedState)));
        factory.createObject(this->executerInstanceSetLedState,
            "SetLedState",
            methodQueue_,
            std::move(adc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLedState));
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>> adc1p_GetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_GetLedState_led_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetLedState,
            "GetLedState",
            methodQueue_,
            std::move(adc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLedState));
        factory.createObject(this->executerInstanceSlayCamera,
            "SlayCamera",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SlayCamera>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SlayCamera));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>> adc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_camera_id>(settings), std::move(adc1p_SetCameraTestPattern)));
        factory.createObject(this->executerInstanceSetCameraTestPattern,
            "SetCameraTestPattern",
            methodQueue_,
            std::move(adc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCameraTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCameraTestPattern));
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>> adc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_camera_id>(settings), std::move(adc1p_ShowCameraOnDisplay)));
        factory.createObject(this->executerInstanceShowCameraOnDisplay,
            "ShowCameraOnDisplay",
            methodQueue_,
            std::move(adc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ShowCameraOnDisplay));
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_port>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>> adc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_ip>(settings), std::move(adc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>> adc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_pass_word>(settings), std::move(adc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>> adc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_user_name>(settings), std::move(adc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>> adc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_path>(settings), std::move(adc4p_PullCameraYuv)));
        factory.createObject(this->executerInstancePullCameraYuv,
            "PullCameraYuv",
            methodQueue_,
            std::move(adc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_PullCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PullCameraYuv));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay",
            methodQueue_,
            std::move(adc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineAllCamerasToDisplay));
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> adc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(adc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->executerInstanceCombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay",
            methodQueue_,
            std::move(adc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineCameraGroupToDisplay));
        factory.createObject(this->executerInstanceStopCameraPreview,
            "StopCameraPreview",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCameraPreview>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCameraPreview));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_RequestDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRequestDumpResult,
            "RequestDumpResult",
            methodQueue_,
            std::move(adc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_RequestDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RequestDumpResult));
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>> adc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_color>(settings), std::move(adc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> adc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_display_id>(settings), std::move(adc2p_SetDisplayTestPattern)));
        factory.createObject(this->executerInstanceSetDisplayTestPattern,
            "SetDisplayTestPattern",
            methodQueue_,
            std::move(adc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetDisplayTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetDisplayTestPattern));
        factory.createObject(this->executerInstanceGnssPpsinStatus,
            "GnssPpsinStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPpsinStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPpsinStatus));
        factory.createObject(this->executerInstanceGnssAvailableSatellites,
            "GnssAvailableSatellites",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAvailableSatellites>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAvailableSatellites));
        factory.createObject(this->executerInstanceGnssBand,
            "GnssBand",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssBand>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssBand));
        factory.createObject(this->executerInstanceGnssPositionInfo,
            "GnssPositionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPositionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPositionInfo));
        factory.createObject(this->executerInstanceGnssGyro,
            "GnssGyro",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssGyro>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssGyro));
        factory.createObject(this->executerInstanceGnssAccele,
            "GnssAccele",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAccele>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAccele));
        factory.createObject(this->executerInstanceHsmStatus,
            "HsmStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_HsmStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_HsmStatus));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetVlan69Ip_ip>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVlan69Ip,
            "SetVlan69Ip",
            methodQueue_,
            std::move(adc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetVlan69Ip>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVlan69Ip));
        factory.createObject(this->executerInstanceGetPocStatus,
            "GetPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPocStatus));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>> adc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetCpuLoad,
            "SetCpuLoad",
            methodQueue_,
            std::move(adc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCpuLoad));
        factory.createObject(this->executerInstanceStopCpuLoad,
            "StopCpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>> adc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetGpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetGpuLoad,
            "SetGpuLoad",
            methodQueue_,
            std::move(adc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetGpuLoad));
        factory.createObject(this->executerInstanceStopGpuLoad,
            "StopGpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopGpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetBpuLoad_level>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetBpuLoad,
            "SetBpuLoad",
            methodQueue_,
            std::move(adc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetBpuLoad));
        factory.createObject(this->executerInstanceStopBpuLoad,
            "StopBpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopBpuLoad));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>> adc1p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>> adc2p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_id>(settings), std::move(adc1p_SetLedState)));
        factory.createObject(this->executerInstanceSetLedState,
            "SetLedState",
            methodQueue_,
            std::move(adc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLedState));
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>> adc1p_GetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_GetLedState_led_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetLedState,
            "GetLedState",
            methodQueue_,
            std::move(adc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLedState));
        factory.createObject(this->executerInstanceSlayCamera,
            "SlayCamera",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SlayCamera>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SlayCamera));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>> adc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_camera_id>(settings), std::move(adc1p_SetCameraTestPattern)));
        factory.createObject(this->executerInstanceSetCameraTestPattern,
            "SetCameraTestPattern",
            methodQueue_,
            std::move(adc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCameraTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCameraTestPattern));
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>> adc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_camera_id>(settings), std::move(adc1p_ShowCameraOnDisplay)));
        factory.createObject(this->executerInstanceShowCameraOnDisplay,
            "ShowCameraOnDisplay",
            methodQueue_,
            std::move(adc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ShowCameraOnDisplay));
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_port>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>> adc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_ip>(settings), std::move(adc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>> adc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_pass_word>(settings), std::move(adc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>> adc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_user_name>(settings), std::move(adc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>> adc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_path>(settings), std::move(adc4p_PullCameraYuv)));
        factory.createObject(this->executerInstancePullCameraYuv,
            "PullCameraYuv",
            methodQueue_,
            std::move(adc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_PullCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PullCameraYuv));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay",
            methodQueue_,
            std::move(adc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineAllCamerasToDisplay));
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> adc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(adc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->executerInstanceCombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay",
            methodQueue_,
            std::move(adc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineCameraGroupToDisplay));
        factory.createObject(this->executerInstanceStopCameraPreview,
            "StopCameraPreview",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCameraPreview>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCameraPreview));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_RequestDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRequestDumpResult,
            "RequestDumpResult",
            methodQueue_,
            std::move(adc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_RequestDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RequestDumpResult));
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>> adc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_color>(settings), std::move(adc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> adc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_display_id>(settings), std::move(adc2p_SetDisplayTestPattern)));
        factory.createObject(this->executerInstanceSetDisplayTestPattern,
            "SetDisplayTestPattern",
            methodQueue_,
            std::move(adc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetDisplayTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetDisplayTestPattern));
        factory.createObject(this->executerInstanceGnssPpsinStatus,
            "GnssPpsinStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPpsinStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPpsinStatus));
        factory.createObject(this->executerInstanceGnssAvailableSatellites,
            "GnssAvailableSatellites",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAvailableSatellites>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAvailableSatellites));
        factory.createObject(this->executerInstanceGnssBand,
            "GnssBand",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssBand>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssBand));
        factory.createObject(this->executerInstanceGnssPositionInfo,
            "GnssPositionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPositionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPositionInfo));
        factory.createObject(this->executerInstanceGnssGyro,
            "GnssGyro",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssGyro>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssGyro));
        factory.createObject(this->executerInstanceGnssAccele,
            "GnssAccele",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAccele>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAccele));
        factory.createObject(this->executerInstanceHsmStatus,
            "HsmStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_HsmStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_HsmStatus));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetVlan69Ip_ip>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVlan69Ip,
            "SetVlan69Ip",
            methodQueue_,
            std::move(adc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetVlan69Ip>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVlan69Ip));
        factory.createObject(this->executerInstanceGetPocStatus,
            "GetPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPocStatus));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>> adc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetCpuLoad,
            "SetCpuLoad",
            methodQueue_,
            std::move(adc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCpuLoad));
        factory.createObject(this->executerInstanceStopCpuLoad,
            "StopCpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>> adc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetGpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetGpuLoad,
            "SetGpuLoad",
            methodQueue_,
            std::move(adc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetGpuLoad));
        factory.createObject(this->executerInstanceStopGpuLoad,
            "StopGpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopGpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetBpuLoad_level>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetBpuLoad,
            "SetBpuLoad",
            methodQueue_,
            std::move(adc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetBpuLoad));
        factory.createObject(this->executerInstanceStopBpuLoad,
            "StopBpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopBpuLoad));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = dvdiagcmd_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        // (de-)serializers and carriers for DvDiagCmd SetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>> adc1p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>> adc2p_SetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, LED_ID, STATE_OF_LED>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetLedState_led_id>(settings), std::move(adc1p_SetLedState)));
        factory.createObject(this->executerInstanceSetLedState,
            "SetLedState",
            methodQueue_,
            std::move(adc2p_SetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetLedState));
        // (de-)serializers and carriers for DvDiagCmd GetLedState
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>> adc1p_GetLedState(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LED_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_GetLedState_led_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetLedState,
            "GetLedState",
            methodQueue_,
            std::move(adc1p_GetLedState),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetLedState>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetLedState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetLedState));
        factory.createObject(this->executerInstanceSlayCamera,
            "SlayCamera",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSlayCamera>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SlayCamera>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SlayCamera));
        // (de-)serializers and carriers for DvDiagCmd SetCameraTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>> adc2p_SetCameraTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCameraTestPattern_camera_id>(settings), std::move(adc1p_SetCameraTestPattern)));
        factory.createObject(this->executerInstanceSetCameraTestPattern,
            "SetCameraTestPattern",
            methodQueue_,
            std::move(adc2p_SetCameraTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCameraTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCameraTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCameraTestPattern));
        // (de-)serializers and carriers for DvDiagCmd ShowCameraOnDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>> adc2p_ShowCameraOnDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_ShowCameraOnDisplay_camera_id>(settings), std::move(adc1p_ShowCameraOnDisplay)));
        factory.createObject(this->executerInstanceShowCameraOnDisplay,
            "ShowCameraOnDisplay",
            methodQueue_,
            std::move(adc2p_ShowCameraOnDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputShowCameraOnDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_ShowCameraOnDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ShowCameraOnDisplay));
        // (de-)serializers and carriers for DvDiagCmd DumpCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_DumpCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_DumpCameraYuv_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceDumpCameraYuv,
            "DumpCameraYuv",
            methodQueue_,
            std::move(adc1p_DumpCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDumpCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DumpCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DumpCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd PullCameraYuv
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_port>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>> adc2p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_sftp_ip>(settings), std::move(adc1p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>> adc3p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_pass_word>(settings), std::move(adc2p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>> adc4p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_user_name>(settings), std::move(adc3p_PullCameraYuv)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>> adc5p_PullCameraYuv(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<5, string, string, string, string, uint32_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_PullCameraYuv_path>(settings), std::move(adc4p_PullCameraYuv)));
        factory.createObject(this->executerInstancePullCameraYuv,
            "PullCameraYuv",
            methodQueue_,
            std::move(adc5p_PullCameraYuv),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputPullCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_PullCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_PullCameraYuv));
        factory.createObject(this->executerInstanceDeleteCameraYuv,
            "DeleteCameraYuv",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDeleteCameraYuv>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_DeleteCameraYuv>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DeleteCameraYuv));
        // (de-)serializers and carriers for DvDiagCmd CombineAllCamerasToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineAllCamerasToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineAllCamerasToDisplay_display_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceCombineAllCamerasToDisplay,
            "CombineAllCamerasToDisplay",
            methodQueue_,
            std::move(adc1p_CombineAllCamerasToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineAllCamerasToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineAllCamerasToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineAllCamerasToDisplay));
        // (de-)serializers and carriers for DvDiagCmd CombineCameraGroupToDisplay
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>> adc1p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_display_id>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>> adc2p_CombineCameraGroupToDisplay(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, CAMERA_GROUP_ID, DISPLAY_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_CombineCameraGroupToDisplay_camera_group_id>(settings), std::move(adc1p_CombineCameraGroupToDisplay)));
        factory.createObject(this->executerInstanceCombineCameraGroupToDisplay,
            "CombineCameraGroupToDisplay",
            methodQueue_,
            std::move(adc2p_CombineCameraGroupToDisplay),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputCombineCameraGroupToDisplay>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_CombineCameraGroupToDisplay>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_CombineCameraGroupToDisplay));
        factory.createObject(this->executerInstanceStopCameraPreview,
            "StopCameraPreview",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCameraPreview>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCameraPreview>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCameraPreview));
        // (de-)serializers and carriers for DvDiagCmd RequestDumpResult
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>> adc1p_RequestDumpResult(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, CAMERA_ID>>(std::make_unique<dvdiagcmd_SD::Deserializer_RequestDumpResult_camera_id>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceRequestDumpResult,
            "RequestDumpResult",
            methodQueue_,
            std::move(adc1p_RequestDumpResult),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputRequestDumpResult>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_RequestDumpResult>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_RequestDumpResult));
        // (de-)serializers and carriers for DvDiagCmd SetDisplayTestPattern
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>> adc1p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_state>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>> adc2p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_color>(settings), std::move(adc1p_SetDisplayTestPattern)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>> adc3p_SetDisplayTestPattern(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, DISPLAY_ID, COLOR, TP_STATE>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetDisplayTestPattern_display_id>(settings), std::move(adc2p_SetDisplayTestPattern)));
        factory.createObject(this->executerInstanceSetDisplayTestPattern,
            "SetDisplayTestPattern",
            methodQueue_,
            std::move(adc3p_SetDisplayTestPattern),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetDisplayTestPattern>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetDisplayTestPattern>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetDisplayTestPattern));
        factory.createObject(this->executerInstanceGnssPpsinStatus,
            "GnssPpsinStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPpsinStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPpsinStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPpsinStatus));
        factory.createObject(this->executerInstanceGnssAvailableSatellites,
            "GnssAvailableSatellites",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAvailableSatellites>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAvailableSatellites>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAvailableSatellites));
        factory.createObject(this->executerInstanceGnssBand,
            "GnssBand",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssBand>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssBand>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssBand));
        factory.createObject(this->executerInstanceGnssPositionInfo,
            "GnssPositionInfo",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssPositionInfo>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssPositionInfo>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssPositionInfo));
        factory.createObject(this->executerInstanceGnssGyro,
            "GnssGyro",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssGyro>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssGyro>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssGyro));
        factory.createObject(this->executerInstanceGnssAccele,
            "GnssAccele",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGnssAccele>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GnssAccele>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GnssAccele));
        factory.createObject(this->executerInstanceHsmStatus,
            "HsmStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputHsmStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_HsmStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_HsmStatus));
        // (de-)serializers and carriers for DvDiagCmd SetVlan69Ip
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SetVlan69Ip(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetVlan69Ip_ip>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetVlan69Ip,
            "SetVlan69Ip",
            methodQueue_,
            std::move(adc1p_SetVlan69Ip),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetVlan69Ip>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetVlan69Ip>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetVlan69Ip));
        factory.createObject(this->executerInstanceGetPocStatus,
            "GetPocStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPocStatus>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_GetPocStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPocStatus));
        // (de-)serializers and carriers for DvDiagCmd SetCpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>> adc1p_SetCpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LoadVector>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetCpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetCpuLoad,
            "SetCpuLoad",
            methodQueue_,
            std::move(adc1p_SetCpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetCpuLoad));
        factory.createObject(this->executerInstanceStopCpuLoad,
            "StopCpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopCpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopCpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopCpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetGpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>> adc1p_SetGpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, LOAD_LEVEL>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetGpuLoad_load>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetGpuLoad,
            "SetGpuLoad",
            methodQueue_,
            std::move(adc1p_SetGpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetGpuLoad));
        factory.createObject(this->executerInstanceStopGpuLoad,
            "StopGpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopGpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopGpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopGpuLoad));
        // (de-)serializers and carriers for DvDiagCmd SetBpuLoad
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_SetBpuLoad(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<dvdiagcmd_SD::Deserializer_SetBpuLoad_level>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSetBpuLoad,
            "SetBpuLoad",
            methodQueue_,
            std::move(adc1p_SetBpuLoad),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_SetBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetBpuLoad));
        factory.createObject(this->executerInstanceStopBpuLoad,
            "StopBpuLoad",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputStopBpuLoad>>(std::make_unique<dvdiagcmd_SD::Serializer_Output_StopBpuLoad>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_StopBpuLoad));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceSetLedState.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetLedState, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetLedState.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GetLedState, this, std::placeholders::_1));
    executerInstanceSlayCamera.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SlayCamera, this));
    executerInstanceSetCameraTestPattern.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetCameraTestPattern, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceShowCameraOnDisplay.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::ShowCameraOnDisplay, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceDumpCameraYuv.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::DumpCameraYuv, this, std::placeholders::_1));
    executerInstancePullCameraYuv.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::PullCameraYuv, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4, std::placeholders::_5));
    executerInstanceDeleteCameraYuv.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::DeleteCameraYuv, this));
    executerInstanceCombineAllCamerasToDisplay.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::CombineAllCamerasToDisplay, this, std::placeholders::_1));
    executerInstanceCombineCameraGroupToDisplay.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::CombineCameraGroupToDisplay, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceStopCameraPreview.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::StopCameraPreview, this));
    executerInstanceRequestDumpResult.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::RequestDumpResult, this, std::placeholders::_1));
    executerInstanceSetDisplayTestPattern.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetDisplayTestPattern, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceGnssPpsinStatus.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssPpsinStatus, this));
    executerInstanceGnssAvailableSatellites.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssAvailableSatellites, this));
    executerInstanceGnssBand.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssBand, this));
    executerInstanceGnssPositionInfo.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssPositionInfo, this));
    executerInstanceGnssGyro.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssGyro, this));
    executerInstanceGnssAccele.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GnssAccele, this));
    executerInstanceHsmStatus.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::HsmStatus, this));
    executerInstanceSetVlan69Ip.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetVlan69Ip, this, std::placeholders::_1));
    executerInstanceGetPocStatus.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::GetPocStatus, this));
    executerInstanceSetCpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetCpuLoad, this, std::placeholders::_1));
    executerInstanceStopCpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::StopCpuLoad, this));
    executerInstanceSetGpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetGpuLoad, this, std::placeholders::_1));
    executerInstanceStopGpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::StopGpuLoad, this));
    executerInstanceSetBpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::SetBpuLoad, this, std::placeholders::_1));
    executerInstanceStopBpuLoad.RegisterProcessingFunction(std::bind(&DvDiagCmdSkeleton::StopBpuLoad, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceSetLedState);
    BaseClass::initComponent(this->executerInstanceGetLedState);
    BaseClass::initComponent(this->executerInstanceSlayCamera);
    BaseClass::initComponent(this->executerInstanceSetCameraTestPattern);
    BaseClass::initComponent(this->executerInstanceShowCameraOnDisplay);
    BaseClass::initComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::initComponent(this->executerInstancePullCameraYuv);
    BaseClass::initComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::initComponent(this->executerInstanceCombineAllCamerasToDisplay);
    BaseClass::initComponent(this->executerInstanceCombineCameraGroupToDisplay);
    BaseClass::initComponent(this->executerInstanceStopCameraPreview);
    BaseClass::initComponent(this->executerInstanceRequestDumpResult);
    BaseClass::initComponent(this->executerInstanceSetDisplayTestPattern);
    BaseClass::initComponent(this->executerInstanceGnssPpsinStatus);
    BaseClass::initComponent(this->executerInstanceGnssAvailableSatellites);
    BaseClass::initComponent(this->executerInstanceGnssBand);
    BaseClass::initComponent(this->executerInstanceGnssPositionInfo);
    BaseClass::initComponent(this->executerInstanceGnssGyro);
    BaseClass::initComponent(this->executerInstanceGnssAccele);
    BaseClass::initComponent(this->executerInstanceHsmStatus);
    BaseClass::initComponent(this->executerInstanceSetVlan69Ip);
    BaseClass::initComponent(this->executerInstanceGetPocStatus);
    BaseClass::initComponent(this->executerInstanceSetCpuLoad);
    BaseClass::initComponent(this->executerInstanceStopCpuLoad);
    BaseClass::initComponent(this->executerInstanceSetGpuLoad);
    BaseClass::initComponent(this->executerInstanceStopGpuLoad);
    BaseClass::initComponent(this->executerInstanceSetBpuLoad);
    BaseClass::initComponent(this->executerInstanceStopBpuLoad);
}

DvDiagCmdSkeleton::~DvDiagCmdSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceSetLedState);
    BaseClass::deinitComponent(this->executerInstanceGetLedState);
    BaseClass::deinitComponent(this->executerInstanceSlayCamera);
    BaseClass::deinitComponent(this->executerInstanceSetCameraTestPattern);
    BaseClass::deinitComponent(this->executerInstanceShowCameraOnDisplay);
    BaseClass::deinitComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::deinitComponent(this->executerInstancePullCameraYuv);
    BaseClass::deinitComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::deinitComponent(this->executerInstanceCombineAllCamerasToDisplay);
    BaseClass::deinitComponent(this->executerInstanceCombineCameraGroupToDisplay);
    BaseClass::deinitComponent(this->executerInstanceStopCameraPreview);
    BaseClass::deinitComponent(this->executerInstanceRequestDumpResult);
    BaseClass::deinitComponent(this->executerInstanceSetDisplayTestPattern);
    BaseClass::deinitComponent(this->executerInstanceGnssPpsinStatus);
    BaseClass::deinitComponent(this->executerInstanceGnssAvailableSatellites);
    BaseClass::deinitComponent(this->executerInstanceGnssBand);
    BaseClass::deinitComponent(this->executerInstanceGnssPositionInfo);
    BaseClass::deinitComponent(this->executerInstanceGnssGyro);
    BaseClass::deinitComponent(this->executerInstanceGnssAccele);
    BaseClass::deinitComponent(this->executerInstanceHsmStatus);
    BaseClass::deinitComponent(this->executerInstanceSetVlan69Ip);
    BaseClass::deinitComponent(this->executerInstanceGetPocStatus);
    BaseClass::deinitComponent(this->executerInstanceSetCpuLoad);
    BaseClass::deinitComponent(this->executerInstanceStopCpuLoad);
    BaseClass::deinitComponent(this->executerInstanceSetGpuLoad);
    BaseClass::deinitComponent(this->executerInstanceStopGpuLoad);
    BaseClass::deinitComponent(this->executerInstanceSetBpuLoad);
    BaseClass::deinitComponent(this->executerInstanceStopBpuLoad);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> DvDiagCmdSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetLedState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetLedState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSlayCamera)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetCameraTestPattern)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceShowCameraOnDisplay)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDumpCameraYuv)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstancePullCameraYuv)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDeleteCameraYuv)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceCombineAllCamerasToDisplay)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceCombineCameraGroupToDisplay)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceStopCameraPreview)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceRequestDumpResult)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetDisplayTestPattern)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssPpsinStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssAvailableSatellites)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssBand)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssPositionInfo)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssGyro)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGnssAccele)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceHsmStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetVlan69Ip)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPocStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetCpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceStopCpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetGpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceStopGpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetBpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceStopBpuLoad)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void DvDiagCmdSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceSetLedState);
    BaseClass::stopOfferComponent(this->executerInstanceGetLedState);
    BaseClass::stopOfferComponent(this->executerInstanceSlayCamera);
    BaseClass::stopOfferComponent(this->executerInstanceSetCameraTestPattern);
    BaseClass::stopOfferComponent(this->executerInstanceShowCameraOnDisplay);
    BaseClass::stopOfferComponent(this->executerInstanceDumpCameraYuv);
    BaseClass::stopOfferComponent(this->executerInstancePullCameraYuv);
    BaseClass::stopOfferComponent(this->executerInstanceDeleteCameraYuv);
    BaseClass::stopOfferComponent(this->executerInstanceCombineAllCamerasToDisplay);
    BaseClass::stopOfferComponent(this->executerInstanceCombineCameraGroupToDisplay);
    BaseClass::stopOfferComponent(this->executerInstanceStopCameraPreview);
    BaseClass::stopOfferComponent(this->executerInstanceRequestDumpResult);
    BaseClass::stopOfferComponent(this->executerInstanceSetDisplayTestPattern);
    BaseClass::stopOfferComponent(this->executerInstanceGnssPpsinStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGnssAvailableSatellites);
    BaseClass::stopOfferComponent(this->executerInstanceGnssBand);
    BaseClass::stopOfferComponent(this->executerInstanceGnssPositionInfo);
    BaseClass::stopOfferComponent(this->executerInstanceGnssGyro);
    BaseClass::stopOfferComponent(this->executerInstanceGnssAccele);
    BaseClass::stopOfferComponent(this->executerInstanceHsmStatus);
    BaseClass::stopOfferComponent(this->executerInstanceSetVlan69Ip);
    BaseClass::stopOfferComponent(this->executerInstanceGetPocStatus);
    BaseClass::stopOfferComponent(this->executerInstanceSetCpuLoad);
    BaseClass::stopOfferComponent(this->executerInstanceStopCpuLoad);
    BaseClass::stopOfferComponent(this->executerInstanceSetGpuLoad);
    BaseClass::stopOfferComponent(this->executerInstanceStopGpuLoad);
    BaseClass::stopOfferComponent(this->executerInstanceSetBpuLoad);
    BaseClass::stopOfferComponent(this->executerInstanceStopBpuLoad);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace dvdiag
} // namespace wave3
} // namespace bosch
} // namespace com
