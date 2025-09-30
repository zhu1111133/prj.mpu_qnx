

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
 * \\file   esminterface_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for EsmInterface
 *
 */
#include "com/bosch/wave3/esm/esminterface_skeleton.h"
#include "com/bosch/wave3/esm/esminterface_mapping.h"
#include "com/bosch/wave3/esm/esminterface_serializer.h"
#include "com/bosch/wave3/esm/esminterface_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace esm 
{
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
static ::com::config::implicit::ProvidedServiceInstance& GetEsmInterfaceProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance EsmInterface_ProvidedImplicitServiceInstances
    {
        &(GetEsmInterfaceServiceIntfCfg()),
        0U
    };
    return EsmInterface_ProvidedImplicitServiceInstances;
}



// Method to check for unmodelled application error codes for GetEsmSwitchFwVersion
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetEsmSwitchFwVersion(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwitchEfuseStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwitchEfuseStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortLinkStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortLinkStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortCurSqiValue
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortCurSqiValue(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortMinSqiValue
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortMinSqiValue(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortPolarityStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortPolarityStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetPortMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetPortMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortSpeed
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortSpeed(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetPortSpeed
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetPortSpeed(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortTestMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortTestMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SetPortTestMode
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SetPortTestMode(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortLineStatus
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortLineStatus(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortDropPktNum
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortDropPktNum(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for EnableTcpdump
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_EnableTcpdump(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DisableTcpDump
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DisableTcpDump(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for EnableSwitchPortMirror
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_EnableSwitchPortMirror(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for DisableSwitchPortMirror
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_DisableSwitchPortMirror(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetPortMibStatistics
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetPortMibStatistics(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwitchATU
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwitchATU(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetMgbe0_0WorkState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetMgbe0_0WorkState(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for ReadSwitchReg
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ReadSwitchReg(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for WriteSwitchReg
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_WriteSwitchReg(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for ReadPhyReg
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ReadPhyReg(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for WritePhyReg
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_WritePhyReg(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for ReadPortFramLoseRate
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_ReadPortFramLoseRate(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for EthWildcardCmd
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_EthWildcardCmd(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for SwitchFwUpdate
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_SwitchFwUpdate(ara::core::ErrorCode code){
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

// Method to check for unmodelled application error codes for GetSwitchFwUpdateState
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_GetSwitchFwUpdateState(ara::core::ErrorCode code){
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


EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

EsmInterfaceSkeleton::EsmInterfaceSkeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void EsmInterfaceSkeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = GetEsmInterfaceProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for EsmInterface Skeleton not configured."}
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
        ::com::serializer::SerializerSettings settings = esminterface_SD::ipcSettings;
        static_cast<void>(settings);

        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Serializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEsmSwitchFwVersion));
        factory.createObject(this->executerInstanceGetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchEfuseStatus));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLinkStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLinkStatus,
            "GetPortLinkStatus",
            methodQueue_,
            std::move(adc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLinkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLinkStatus));
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortCurSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortCurSqiValue,
            "GetPortCurSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortCurSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortCurSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMinSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMinSqiValue,
            "GetPortMinSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMinSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMinSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortPolarityStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortPolarityStatus,
            "GetPortPolarityStatus",
            methodQueue_,
            std::move(adc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortPolarityStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortPolarityStatus));
        // (de-)serializers and carriers for EsmInterface GetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMode,
            "GetPortMode",
            methodQueue_,
            std::move(adc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMode));
        // (de-)serializers and carriers for EsmInterface SetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>> adc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>> adc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_portNo>(settings), std::move(adc1p_SetPortMode)));
        factory.createObject(this->executerInstanceSetPortMode,
            "SetPortMode",
            methodQueue_,
            std::move(adc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortMode));
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortSpeed_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortSpeed,
            "GetPortSpeed",
            methodQueue_,
            std::move(adc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortSpeed));
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>> adc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_speed>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>> adc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_portNo>(settings), std::move(adc1p_SetPortSpeed)));
        factory.createObject(this->executerInstanceSetPortSpeed,
            "SetPortSpeed",
            methodQueue_,
            std::move(adc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortSpeed));
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortTestMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortTestMode,
            "GetPortTestMode",
            methodQueue_,
            std::move(adc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortTestMode));
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_portNo>(settings), std::move(adc1p_SetPortTestMode)));
        factory.createObject(this->executerInstanceSetPortTestMode,
            "SetPortTestMode",
            methodQueue_,
            std::move(adc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortTestMode));
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLineStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLineStatus,
            "GetPortLineStatus",
            methodQueue_,
            std::move(adc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLineStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLineStatus));
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortDropPktNum_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortDropPktNum,
            "GetPortDropPktNum",
            methodQueue_,
            std::move(adc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortDropPktNum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortDropPktNum));
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_dumpPort>(settings), std::move(adc1p_EnableTcpdump)));
        factory.createObject(this->executerInstanceEnableTcpdump,
            "EnableTcpdump",
            methodQueue_,
            std::move(adc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Serializer_Output_EnableTcpdump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableTcpdump));
        factory.createObject(this->executerInstanceDisableTcpDump,
            "DisableTcpDump",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Serializer_Output_DisableTcpDump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableTcpDump));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>> adc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(adc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>> adc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_dstPort>(settings), std::move(adc2p_EnableSwitchPortMirror)));
        factory.createObject(this->executerInstanceEnableSwitchPortMirror,
            "EnableSwitchPortMirror",
            methodQueue_,
            std::move(adc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableSwitchPortMirror));
        factory.createObject(this->executerInstanceDisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableSwitchPortMirror));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMibStatistics_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMibStatistics,
            "GetPortMibStatistics",
            methodQueue_,
            std::move(adc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMibStatistics>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMibStatistics));
        factory.createObject(this->executerInstanceGetSwitchATU,
            "GetSwitchATU",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchATU>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchATU));
        factory.createObject(this->executerInstanceGetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Serializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetMgbe0_0WorkState));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_port>(settings), std::move(adc1p_ReadSwitchReg)));
        factory.createObject(this->executerInstanceReadSwitchReg,
            "ReadSwitchReg",
            methodQueue_,
            std::move(adc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadSwitchReg));
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regAddr>(settings), std::move(adc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_port>(settings), std::move(adc2p_WriteSwitchReg)));
        factory.createObject(this->executerInstanceWriteSwitchReg,
            "WriteSwitchReg",
            methodQueue_,
            std::move(adc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_WriteSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteSwitchReg));
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_devAddr>(settings), std::move(adc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>> adc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_port>(settings), std::move(adc2p_ReadPhyReg)));
        factory.createObject(this->executerInstanceReadPhyReg,
            "ReadPhyReg",
            methodQueue_,
            std::move(adc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPhyReg));
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regAddr>(settings), std::move(adc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_devAddr>(settings), std::move(adc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> adc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_port>(settings), std::move(adc3p_WritePhyReg)));
        factory.createObject(this->executerInstanceWritePhyReg,
            "WritePhyReg",
            methodQueue_,
            std::move(adc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_WritePhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WritePhyReg));
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPortFramLoseRate_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadPortFramLoseRate,
            "ReadPortFramLoseRate",
            methodQueue_,
            std::move(adc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPortFramLoseRate));
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_EthWildcardCmd_reqCmd>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEthWildcardCmd,
            "EthWildcardCmd",
            methodQueue_,
            std::move(adc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Serializer_Output_EthWildcardCmd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EthWildcardCmd));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwitchFwUpdate>> nps_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_SwitchFwUpdate_FwFileName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwitchFwUpdate,
            "SwitchFwUpdate",
            methodQueue_,
            std::move(adc1p_SwitchFwUpdate),
            std::move(nps_Output_SwitchFwUpdate),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwitchFwUpdate));
        factory.createObject(this->executerInstanceGetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchFwUpdateState));
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        ::com::serializer::SerializerSettings settings = esminterface_SD::ipcSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Serializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEsmSwitchFwVersion));
        factory.createObject(this->executerInstanceGetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchEfuseStatus));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLinkStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLinkStatus,
            "GetPortLinkStatus",
            methodQueue_,
            std::move(adc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLinkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLinkStatus));
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortCurSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortCurSqiValue,
            "GetPortCurSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortCurSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortCurSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMinSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMinSqiValue,
            "GetPortMinSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMinSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMinSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortPolarityStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortPolarityStatus,
            "GetPortPolarityStatus",
            methodQueue_,
            std::move(adc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortPolarityStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortPolarityStatus));
        // (de-)serializers and carriers for EsmInterface GetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMode,
            "GetPortMode",
            methodQueue_,
            std::move(adc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMode));
        // (de-)serializers and carriers for EsmInterface SetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>> adc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>> adc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_portNo>(settings), std::move(adc1p_SetPortMode)));
        factory.createObject(this->executerInstanceSetPortMode,
            "SetPortMode",
            methodQueue_,
            std::move(adc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortMode));
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortSpeed_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortSpeed,
            "GetPortSpeed",
            methodQueue_,
            std::move(adc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortSpeed));
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>> adc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_speed>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>> adc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_portNo>(settings), std::move(adc1p_SetPortSpeed)));
        factory.createObject(this->executerInstanceSetPortSpeed,
            "SetPortSpeed",
            methodQueue_,
            std::move(adc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortSpeed));
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortTestMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortTestMode,
            "GetPortTestMode",
            methodQueue_,
            std::move(adc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortTestMode));
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_portNo>(settings), std::move(adc1p_SetPortTestMode)));
        factory.createObject(this->executerInstanceSetPortTestMode,
            "SetPortTestMode",
            methodQueue_,
            std::move(adc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortTestMode));
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLineStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLineStatus,
            "GetPortLineStatus",
            methodQueue_,
            std::move(adc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLineStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLineStatus));
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortDropPktNum_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortDropPktNum,
            "GetPortDropPktNum",
            methodQueue_,
            std::move(adc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortDropPktNum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortDropPktNum));
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_dumpPort>(settings), std::move(adc1p_EnableTcpdump)));
        factory.createObject(this->executerInstanceEnableTcpdump,
            "EnableTcpdump",
            methodQueue_,
            std::move(adc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Serializer_Output_EnableTcpdump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableTcpdump));
        factory.createObject(this->executerInstanceDisableTcpDump,
            "DisableTcpDump",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Serializer_Output_DisableTcpDump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableTcpDump));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>> adc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(adc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>> adc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_dstPort>(settings), std::move(adc2p_EnableSwitchPortMirror)));
        factory.createObject(this->executerInstanceEnableSwitchPortMirror,
            "EnableSwitchPortMirror",
            methodQueue_,
            std::move(adc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableSwitchPortMirror));
        factory.createObject(this->executerInstanceDisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableSwitchPortMirror));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMibStatistics_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMibStatistics,
            "GetPortMibStatistics",
            methodQueue_,
            std::move(adc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMibStatistics>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMibStatistics));
        factory.createObject(this->executerInstanceGetSwitchATU,
            "GetSwitchATU",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchATU>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchATU));
        factory.createObject(this->executerInstanceGetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Serializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetMgbe0_0WorkState));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_port>(settings), std::move(adc1p_ReadSwitchReg)));
        factory.createObject(this->executerInstanceReadSwitchReg,
            "ReadSwitchReg",
            methodQueue_,
            std::move(adc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadSwitchReg));
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regAddr>(settings), std::move(adc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_port>(settings), std::move(adc2p_WriteSwitchReg)));
        factory.createObject(this->executerInstanceWriteSwitchReg,
            "WriteSwitchReg",
            methodQueue_,
            std::move(adc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_WriteSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteSwitchReg));
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_devAddr>(settings), std::move(adc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>> adc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_port>(settings), std::move(adc2p_ReadPhyReg)));
        factory.createObject(this->executerInstanceReadPhyReg,
            "ReadPhyReg",
            methodQueue_,
            std::move(adc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPhyReg));
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regAddr>(settings), std::move(adc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_devAddr>(settings), std::move(adc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> adc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_port>(settings), std::move(adc3p_WritePhyReg)));
        factory.createObject(this->executerInstanceWritePhyReg,
            "WritePhyReg",
            methodQueue_,
            std::move(adc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_WritePhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WritePhyReg));
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPortFramLoseRate_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadPortFramLoseRate,
            "ReadPortFramLoseRate",
            methodQueue_,
            std::move(adc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPortFramLoseRate));
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_EthWildcardCmd_reqCmd>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEthWildcardCmd,
            "EthWildcardCmd",
            methodQueue_,
            std::move(adc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Serializer_Output_EthWildcardCmd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EthWildcardCmd));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwitchFwUpdate>> nps_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_SwitchFwUpdate_FwFileName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwitchFwUpdate,
            "SwitchFwUpdate",
            methodQueue_,
            std::move(adc1p_SwitchFwUpdate),
            std::move(nps_Output_SwitchFwUpdate),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwitchFwUpdate));
        factory.createObject(this->executerInstanceGetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchFwUpdateState));
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        ::com::serializer::SerializerSettings settings = esminterface_SD::someipSettings;
        static_cast<void>(settings);

        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
        factory.createObject(this->executerInstanceGetEsmSwitchFwVersion,
            "GetEsmSwitchFwVersion",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetEsmSwitchFwVersion>>(std::make_unique<esminterface_SD::Serializer_Output_GetEsmSwitchFwVersion>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetEsmSwitchFwVersion));
        factory.createObject(this->executerInstanceGetSwitchEfuseStatus,
            "GetSwitchEfuseStatus",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchEfuseStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchEfuseStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchEfuseStatus));
        // (de-)serializers and carriers for EsmInterface GetPortLinkStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLinkStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLinkStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLinkStatus,
            "GetPortLinkStatus",
            methodQueue_,
            std::move(adc1p_GetPortLinkStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLinkStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLinkStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLinkStatus));
        // (de-)serializers and carriers for EsmInterface GetPortCurSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortCurSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortCurSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortCurSqiValue,
            "GetPortCurSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortCurSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortCurSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortCurSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortCurSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortMinSqiValue
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMinSqiValue(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMinSqiValue_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMinSqiValue,
            "GetPortMinSqiValue",
            methodQueue_,
            std::move(adc1p_GetPortMinSqiValue),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMinSqiValue>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMinSqiValue>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMinSqiValue));
        // (de-)serializers and carriers for EsmInterface GetPortPolarityStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortPolarityStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortPolarityStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortPolarityStatus,
            "GetPortPolarityStatus",
            methodQueue_,
            std::move(adc1p_GetPortPolarityStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortPolarityStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortPolarityStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortPolarityStatus));
        // (de-)serializers and carriers for EsmInterface GetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMode,
            "GetPortMode",
            methodQueue_,
            std::move(adc1p_GetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMode));
        // (de-)serializers and carriers for EsmInterface SetPortMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>> adc1p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>> adc2p_SetPortMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortMode>>(std::make_unique<esminterface_SD::Deserializer_SetPortMode_portNo>(settings), std::move(adc1p_SetPortMode)));
        factory.createObject(this->executerInstanceSetPortMode,
            "SetPortMode",
            methodQueue_,
            std::move(adc2p_SetPortMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortMode));
        // (de-)serializers and carriers for EsmInterface GetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortSpeed_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortSpeed,
            "GetPortSpeed",
            methodQueue_,
            std::move(adc1p_GetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortSpeed));
        // (de-)serializers and carriers for EsmInterface SetPortSpeed
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>> adc1p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_speed>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>> adc2p_SetPortSpeed(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_PortSpeed>>(std::make_unique<esminterface_SD::Deserializer_SetPortSpeed_portNo>(settings), std::move(adc1p_SetPortSpeed)));
        factory.createObject(this->executerInstanceSetPortSpeed,
            "SetPortSpeed",
            methodQueue_,
            std::move(adc2p_SetPortSpeed),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortSpeed>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortSpeed>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortSpeed));
        // (de-)serializers and carriers for EsmInterface GetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortTestMode_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortTestMode,
            "GetPortTestMode",
            methodQueue_,
            std::move(adc1p_GetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortTestMode));
        // (de-)serializers and carriers for EsmInterface SetPortTestMode
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_mode>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>> adc2p_SetPortTestMode(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, vector_uint8_t, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_SetPortTestMode_portNo>(settings), std::move(adc1p_SetPortTestMode)));
        factory.createObject(this->executerInstanceSetPortTestMode,
            "SetPortTestMode",
            methodQueue_,
            std::move(adc2p_SetPortTestMode),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputSetPortTestMode>>(std::make_unique<esminterface_SD::Serializer_Output_SetPortTestMode>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SetPortTestMode));
        // (de-)serializers and carriers for EsmInterface GetPortLineStatus
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortLineStatus(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortLineStatus_portNo>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortLineStatus,
            "GetPortLineStatus",
            methodQueue_,
            std::move(adc1p_GetPortLineStatus),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortLineStatus>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortLineStatus>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortLineStatus));
        // (de-)serializers and carriers for EsmInterface GetPortDropPktNum
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_GetPortDropPktNum(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortDropPktNum_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortDropPktNum,
            "GetPortDropPktNum",
            methodQueue_,
            std::move(adc1p_GetPortDropPktNum),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortDropPktNum>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortDropPktNum>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortDropPktNum));
        // (de-)serializers and carriers for EsmInterface EnableTcpdump
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_EnableTcpdump(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableTcpdump_dumpPort>(settings), std::move(adc1p_EnableTcpdump)));
        factory.createObject(this->executerInstanceEnableTcpdump,
            "EnableTcpdump",
            methodQueue_,
            std::move(adc2p_EnableTcpdump),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableTcpdump>>(std::make_unique<esminterface_SD::Serializer_Output_EnableTcpdump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableTcpdump));
        factory.createObject(this->executerInstanceDisableTcpDump,
            "DisableTcpDump",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableTcpDump>>(std::make_unique<esminterface_SD::Serializer_Output_DisableTcpDump>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableTcpDump));
        // (de-)serializers and carriers for EsmInterface EnableSwitchPortMirror
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_time>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>> adc2p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_srcPortMask>(settings), std::move(adc1p_EnableSwitchPortMirror)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>> adc3p_EnableSwitchPortMirror(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_EnableSwitchPortMirror_dstPort>(settings), std::move(adc2p_EnableSwitchPortMirror)));
        factory.createObject(this->executerInstanceEnableSwitchPortMirror,
            "EnableSwitchPortMirror",
            methodQueue_,
            std::move(adc3p_EnableSwitchPortMirror),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEnableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_EnableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EnableSwitchPortMirror));
        factory.createObject(this->executerInstanceDisableSwitchPortMirror,
            "DisableSwitchPortMirror",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputDisableSwitchPortMirror>>(std::make_unique<esminterface_SD::Serializer_Output_DisableSwitchPortMirror>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_DisableSwitchPortMirror));
        // (de-)serializers and carriers for EsmInterface GetPortMibStatistics
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>> adc1p_GetPortMibStatistics(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint8_t>>(std::make_unique<esminterface_SD::Deserializer_GetPortMibStatistics_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceGetPortMibStatistics,
            "GetPortMibStatistics",
            methodQueue_,
            std::move(adc1p_GetPortMibStatistics),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetPortMibStatistics>>(std::make_unique<esminterface_SD::Serializer_Output_GetPortMibStatistics>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetPortMibStatistics));
        factory.createObject(this->executerInstanceGetSwitchATU,
            "GetSwitchATU",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchATU>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchATU>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchATU));
        factory.createObject(this->executerInstanceGetMgbe0_0WorkState,
            "GetMgbe0_0WorkState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetMgbe0_0WorkState>>(std::make_unique<esminterface_SD::Serializer_Output_GetMgbe0_0WorkState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetMgbe0_0WorkState));
        // (de-)serializers and carriers for EsmInterface ReadSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadSwitchReg_port>(settings), std::move(adc1p_ReadSwitchReg)));
        factory.createObject(this->executerInstanceReadSwitchReg,
            "ReadSwitchReg",
            methodQueue_,
            std::move(adc2p_ReadSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadSwitchReg));
        // (de-)serializers and carriers for EsmInterface WriteSwitchReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_regAddr>(settings), std::move(adc1p_WriteSwitchReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WriteSwitchReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WriteSwitchReg_port>(settings), std::move(adc2p_WriteSwitchReg)));
        factory.createObject(this->executerInstanceWriteSwitchReg,
            "WriteSwitchReg",
            methodQueue_,
            std::move(adc3p_WriteSwitchReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWriteSwitchReg>>(std::make_unique<esminterface_SD::Serializer_Output_WriteSwitchReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WriteSwitchReg));
        // (de-)serializers and carriers for EsmInterface ReadPhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>> adc1p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_regAddr>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>> adc2p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_devAddr>(settings), std::move(adc1p_ReadPhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>> adc3p_ReadPhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint8_t, uint16_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPhyReg_port>(settings), std::move(adc2p_ReadPhyReg)));
        factory.createObject(this->executerInstanceReadPhyReg,
            "ReadPhyReg",
            methodQueue_,
            std::move(adc3p_ReadPhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPhyReg));
        // (de-)serializers and carriers for EsmInterface WritePhyReg
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>> adc1p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regVal>(settings), std::move(adc0up)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>> adc2p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<2, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_regAddr>(settings), std::move(adc1p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>> adc3p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<3, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_devAddr>(settings), std::move(adc2p_WritePhyReg)));
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>> adc4p_WritePhyReg(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<4, uint8_t, uint8_t, uint16_t, uint32_t>>(std::make_unique<esminterface_SD::Deserializer_WritePhyReg_port>(settings), std::move(adc3p_WritePhyReg)));
        factory.createObject(this->executerInstanceWritePhyReg,
            "WritePhyReg",
            methodQueue_,
            std::move(adc4p_WritePhyReg),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputWritePhyReg>>(std::make_unique<esminterface_SD::Serializer_Output_WritePhyReg>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_WritePhyReg));
        // (de-)serializers and carriers for EsmInterface ReadPortFramLoseRate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>> adc1p_ReadPortFramLoseRate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, vector_uint8_t>>(std::make_unique<esminterface_SD::Deserializer_ReadPortFramLoseRate_port>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceReadPortFramLoseRate,
            "ReadPortFramLoseRate",
            methodQueue_,
            std::move(adc1p_ReadPortFramLoseRate),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputReadPortFramLoseRate>>(std::make_unique<esminterface_SD::Serializer_Output_ReadPortFramLoseRate>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_ReadPortFramLoseRate));
        // (de-)serializers and carriers for EsmInterface EthWildcardCmd
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_EthWildcardCmd(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_EthWildcardCmd_reqCmd>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceEthWildcardCmd,
            "EthWildcardCmd",
            methodQueue_,
            std::move(adc1p_EthWildcardCmd),
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputEthWildcardCmd>>(std::make_unique<esminterface_SD::Serializer_Output_EthWildcardCmd>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_EthWildcardCmd));
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<OutputSwitchFwUpdate>> nps_Output_SwitchFwUpdate(nullptr);
        // (de-)serializers and carriers for EsmInterface SwitchFwUpdate
        //due to unique_ptr for all functions:
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, string>> adc1p_SwitchFwUpdate(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, string>>(std::make_unique<esminterface_SD::Deserializer_SwitchFwUpdate_FwFileName>(settings), std::move(adc0up)));
        factory.createObject(this->executerInstanceSwitchFwUpdate,
            "SwitchFwUpdate",
            methodQueue_,
            std::move(adc1p_SwitchFwUpdate),
            std::move(nps_Output_SwitchFwUpdate),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_SwitchFwUpdate));
        factory.createObject(this->executerInstanceGetSwitchFwUpdateState,
            "GetSwitchFwUpdateState",
            methodQueue_,
            ara::com::UniquePtr<::com::serializer::ISerializer<OutputGetSwitchFwUpdateState>>(std::make_unique<esminterface_SD::Serializer_Output_GetSwitchFwUpdateState>(settings)),
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_GetSwitchFwUpdateState));
        break;
    }
    default:;
    }

    // Register processing functions for methods
    executerInstanceGetEsmSwitchFwVersion.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetEsmSwitchFwVersion, this));
    executerInstanceGetSwitchEfuseStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchEfuseStatus, this));
    executerInstanceGetPortLinkStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortLinkStatus, this, std::placeholders::_1));
    executerInstanceGetPortCurSqiValue.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortCurSqiValue, this, std::placeholders::_1));
    executerInstanceGetPortMinSqiValue.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMinSqiValue, this, std::placeholders::_1));
    executerInstanceGetPortPolarityStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortPolarityStatus, this, std::placeholders::_1));
    executerInstanceGetPortMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMode, this, std::placeholders::_1));
    executerInstanceSetPortMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortMode, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetPortSpeed.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortSpeed, this, std::placeholders::_1));
    executerInstanceSetPortSpeed.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortSpeed, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetPortTestMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortTestMode, this, std::placeholders::_1));
    executerInstanceSetPortTestMode.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SetPortTestMode, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceGetPortLineStatus.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortLineStatus, this, std::placeholders::_1));
    executerInstanceGetPortDropPktNum.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortDropPktNum, this, std::placeholders::_1));
    executerInstanceEnableTcpdump.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EnableTcpdump, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceDisableTcpDump.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::DisableTcpDump, this));
    executerInstanceEnableSwitchPortMirror.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EnableSwitchPortMirror, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceDisableSwitchPortMirror.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::DisableSwitchPortMirror, this));
    executerInstanceGetPortMibStatistics.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetPortMibStatistics, this, std::placeholders::_1));
    executerInstanceGetSwitchATU.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchATU, this));
    executerInstanceGetMgbe0_0WorkState.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetMgbe0_0WorkState, this));
    executerInstanceReadSwitchReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadSwitchReg, this, std::placeholders::_1, std::placeholders::_2));
    executerInstanceWriteSwitchReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::WriteSwitchReg, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceReadPhyReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadPhyReg, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    executerInstanceWritePhyReg.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::WritePhyReg, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));
    executerInstanceReadPortFramLoseRate.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::ReadPortFramLoseRate, this, std::placeholders::_1));
    executerInstanceEthWildcardCmd.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::EthWildcardCmd, this, std::placeholders::_1));
    executerInstanceSwitchFwUpdate.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::SwitchFwUpdate, this, std::placeholders::_1));
    executerInstanceGetSwitchFwUpdateState.RegisterProcessingFunction(std::bind(&EsmInterfaceSkeleton::GetSwitchFwUpdateState, this));

    // Initialize all components
    BaseClass::initComponent(this->executerInstanceGetEsmSwitchFwVersion);
    BaseClass::initComponent(this->executerInstanceGetSwitchEfuseStatus);
    BaseClass::initComponent(this->executerInstanceGetPortLinkStatus);
    BaseClass::initComponent(this->executerInstanceGetPortCurSqiValue);
    BaseClass::initComponent(this->executerInstanceGetPortMinSqiValue);
    BaseClass::initComponent(this->executerInstanceGetPortPolarityStatus);
    BaseClass::initComponent(this->executerInstanceGetPortMode);
    BaseClass::initComponent(this->executerInstanceSetPortMode);
    BaseClass::initComponent(this->executerInstanceGetPortSpeed);
    BaseClass::initComponent(this->executerInstanceSetPortSpeed);
    BaseClass::initComponent(this->executerInstanceGetPortTestMode);
    BaseClass::initComponent(this->executerInstanceSetPortTestMode);
    BaseClass::initComponent(this->executerInstanceGetPortLineStatus);
    BaseClass::initComponent(this->executerInstanceGetPortDropPktNum);
    BaseClass::initComponent(this->executerInstanceEnableTcpdump);
    BaseClass::initComponent(this->executerInstanceDisableTcpDump);
    BaseClass::initComponent(this->executerInstanceEnableSwitchPortMirror);
    BaseClass::initComponent(this->executerInstanceDisableSwitchPortMirror);
    BaseClass::initComponent(this->executerInstanceGetPortMibStatistics);
    BaseClass::initComponent(this->executerInstanceGetSwitchATU);
    BaseClass::initComponent(this->executerInstanceGetMgbe0_0WorkState);
    BaseClass::initComponent(this->executerInstanceReadSwitchReg);
    BaseClass::initComponent(this->executerInstanceWriteSwitchReg);
    BaseClass::initComponent(this->executerInstanceReadPhyReg);
    BaseClass::initComponent(this->executerInstanceWritePhyReg);
    BaseClass::initComponent(this->executerInstanceReadPortFramLoseRate);
    BaseClass::initComponent(this->executerInstanceEthWildcardCmd);
    BaseClass::initComponent(this->executerInstanceSwitchFwUpdate);
    BaseClass::initComponent(this->executerInstanceGetSwitchFwUpdateState);
}

EsmInterfaceSkeleton::~EsmInterfaceSkeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    BaseClass::deinitComponent(this->executerInstanceGetEsmSwitchFwVersion);
    BaseClass::deinitComponent(this->executerInstanceGetSwitchEfuseStatus);
    BaseClass::deinitComponent(this->executerInstanceGetPortLinkStatus);
    BaseClass::deinitComponent(this->executerInstanceGetPortCurSqiValue);
    BaseClass::deinitComponent(this->executerInstanceGetPortMinSqiValue);
    BaseClass::deinitComponent(this->executerInstanceGetPortPolarityStatus);
    BaseClass::deinitComponent(this->executerInstanceGetPortMode);
    BaseClass::deinitComponent(this->executerInstanceSetPortMode);
    BaseClass::deinitComponent(this->executerInstanceGetPortSpeed);
    BaseClass::deinitComponent(this->executerInstanceSetPortSpeed);
    BaseClass::deinitComponent(this->executerInstanceGetPortTestMode);
    BaseClass::deinitComponent(this->executerInstanceSetPortTestMode);
    BaseClass::deinitComponent(this->executerInstanceGetPortLineStatus);
    BaseClass::deinitComponent(this->executerInstanceGetPortDropPktNum);
    BaseClass::deinitComponent(this->executerInstanceEnableTcpdump);
    BaseClass::deinitComponent(this->executerInstanceDisableTcpDump);
    BaseClass::deinitComponent(this->executerInstanceEnableSwitchPortMirror);
    BaseClass::deinitComponent(this->executerInstanceDisableSwitchPortMirror);
    BaseClass::deinitComponent(this->executerInstanceGetPortMibStatistics);
    BaseClass::deinitComponent(this->executerInstanceGetSwitchATU);
    BaseClass::deinitComponent(this->executerInstanceGetMgbe0_0WorkState);
    BaseClass::deinitComponent(this->executerInstanceReadSwitchReg);
    BaseClass::deinitComponent(this->executerInstanceWriteSwitchReg);
    BaseClass::deinitComponent(this->executerInstanceReadPhyReg);
    BaseClass::deinitComponent(this->executerInstanceWritePhyReg);
    BaseClass::deinitComponent(this->executerInstanceReadPortFramLoseRate);
    BaseClass::deinitComponent(this->executerInstanceEthWildcardCmd);
    BaseClass::deinitComponent(this->executerInstanceSwitchFwUpdate);
    BaseClass::deinitComponent(this->executerInstanceGetSwitchFwUpdateState);
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> EsmInterfaceSkeleton::OfferService()
{
    BaseClass::init();
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetEsmSwitchFwVersion)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwitchEfuseStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortLinkStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortCurSqiValue)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortMinSqiValue)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortPolarityStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetPortMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortSpeed)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetPortSpeed)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortTestMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSetPortTestMode)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortLineStatus)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortDropPktNum)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceEnableTcpdump)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDisableTcpDump)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceEnableSwitchPortMirror)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceDisableSwitchPortMirror)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetPortMibStatistics)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwitchATU)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetMgbe0_0WorkState)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceReadSwitchReg)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceWriteSwitchReg)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceReadPhyReg)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceWritePhyReg)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceReadPortFramLoseRate)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceEthWildcardCmd)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceSwitchFwUpdate)};
      if (!result.HasValue())
      {
          return result;
      }
    }
    {
      ara::core::Result<void> result{BaseClass::offerComponent(this->executerInstanceGetSwitchFwUpdateState)};
      if (!result.HasValue())
      {
          return result;
      }
    }

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

void EsmInterfaceSkeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    BaseClass::stopOfferComponent(this->executerInstanceGetEsmSwitchFwVersion);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwitchEfuseStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortLinkStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortCurSqiValue);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortMinSqiValue);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortPolarityStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortMode);
    BaseClass::stopOfferComponent(this->executerInstanceSetPortMode);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortSpeed);
    BaseClass::stopOfferComponent(this->executerInstanceSetPortSpeed);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortTestMode);
    BaseClass::stopOfferComponent(this->executerInstanceSetPortTestMode);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortLineStatus);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortDropPktNum);
    BaseClass::stopOfferComponent(this->executerInstanceEnableTcpdump);
    BaseClass::stopOfferComponent(this->executerInstanceDisableTcpDump);
    BaseClass::stopOfferComponent(this->executerInstanceEnableSwitchPortMirror);
    BaseClass::stopOfferComponent(this->executerInstanceDisableSwitchPortMirror);
    BaseClass::stopOfferComponent(this->executerInstanceGetPortMibStatistics);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwitchATU);
    BaseClass::stopOfferComponent(this->executerInstanceGetMgbe0_0WorkState);
    BaseClass::stopOfferComponent(this->executerInstanceReadSwitchReg);
    BaseClass::stopOfferComponent(this->executerInstanceWriteSwitchReg);
    BaseClass::stopOfferComponent(this->executerInstanceReadPhyReg);
    BaseClass::stopOfferComponent(this->executerInstanceWritePhyReg);
    BaseClass::stopOfferComponent(this->executerInstanceReadPortFramLoseRate);
    BaseClass::stopOfferComponent(this->executerInstanceEthWildcardCmd);
    BaseClass::stopOfferComponent(this->executerInstanceSwitchFwUpdate);
    BaseClass::stopOfferComponent(this->executerInstanceGetSwitchFwUpdateState);
    BaseClass::deinit();
}

} // namespace skeleton
} // namespace esm
} // namespace wave3
} // namespace bosch
} // namespace com
