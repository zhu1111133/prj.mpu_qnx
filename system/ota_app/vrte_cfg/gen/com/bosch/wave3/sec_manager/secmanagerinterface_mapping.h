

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

#ifndef COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_MAPPING_HPP_INCLUDED
#define COM_BOSCH_WAVE3_SEC_MANAGER_SECMANAGERINTERFACE_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: SecManagerInterface
 * 
 * *****************************/


/** \brief Method to get service configuration for service proxy and skeleton */
static ::com::config::implicit::Deployment& GetSecManagerInterfaceServiceIntfCfg()
{


    /***************
    * Methods
    * **************/

    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method SecManagerInterface_MethodConfigs[]
    {
        {"GenerateHash", 0U, 200U, 200U, 20U},
        {"GetALLKeyInjectResult", 1U, 128U, 128U, 20U},
        {"GetHash", 2U, 4096U, 4096U, 20U},
        {"GetHSMStatus", 3U, 100U, 100U, 20U},
        {"GetJtagPflashProtectionStatus", 4U, 100U, 100U, 20U},
        {"GetKeyInjectResult", 5U, 100U, 100U, 20U},
        {"GetKeyStatus", 6U, 100U, 100U, 20U},
        {"GetLifecycle", 7U, 120U, 120U, 20U},
        {"GetPublicKeyCheckSum", 8U, 100U, 100U, 20U},
        {"GetRBChallenge", 9U, 200U, 200U, 20U},
        {"GetSecureFlag", 10U, 100U, 100U, 20U},
        {"GetSeed", 11U, 1024U, 1024U, 20U},
        {"GetSignatureKeyType", 12U, 120U, 120U, 20U},
        {"GetTC377Lifecycle", 13U, 100U, 100U, 20U},
        {"InjectKey", 14U, 1024U, 1024U, 20U},
        {"InjectOEMKey", 15U, 4096U, 4096U, 20U},
        {"InjectSWK1K2", 16U, 4096U, 4096U, 20U},
        {"ResetRPAKey", 17U, 100U, 100U, 20U},
        {"RsaVerify", 18U, 2048U, 2048U, 20U},
        {"SecAccVerify", 19U, 2048U, 2048U, 20U},
        {"SetJtagPflashPassword", 20U, 120U, 120U, 20U},
        {"SetLifecycle", 21U, 120U, 120U, 20U},
        {"SetSecureFlag", 22U, 100U, 100U, 20U},
        {"VerifyBFSignature", 23U, 500U, 500U, 20U},
        {"VerifyOEMResponse", 24U, 200U, 200U, 20U},
        {"VerifyRBResponse", 25U, 1024U, 1024U, 20U}
    };



    /******************************
    *
    * Service Configuration: SecManagerInterface
    *
    * *****************************/
    /** \brief Configuration Container */
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static struct ::com::config::implicit::Deployment SecManagerInterface_ServiceIntfCfg
    {
        "com.bosch.wave3.sec_manager.SecManagerInterface",
        SecManagerInterface::GetServiceIdentifier(),
        nullptr,
        SecManagerInterface_MethodConfigs,
        nullptr
    };
    return SecManagerInterface_ServiceIntfCfg;
}

} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
