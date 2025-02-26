//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string>

#include "ldr/Loader.hpp"
#include "utils/Try.hpp"
namespace exm
{
namespace ldr
{

StdReturnType MyLoader::start(ILoaderRegistrar& reg)
{
    // Get the EXM's SecPol type name and write it to a file
    // secpol_file_t* secpolFileHandler = secpol_open("/opt/vrte/exm-aap-execution-manager/lib/qnx_abilities/secpol/secpol.bin", 0);
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    if (secpolFileHandler == nullptr)
    {
        printf("Failed to open a policy file\n");
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        printf("policy file could be opened with secpol_open.\n");
    }

    uint32_t exmSecPolTypeId = secpol_type_id();
    const char* exmSecPolTypeName = secpol_get_type_name(secpolFileHandler, exmSecPolTypeId);
    FILE* file = fopen("EXM_SecPol.txt", "w");
    if (fputs(exmSecPolTypeName, file) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if (fclose(file) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    secpol_close(secpolFileHandler);

    (void)reg;
    return StdReturnType::OK;
}

StdReturnType MyLoader::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Don't change the scheduling parameters for the EM
    (void)sch_policy;
    (void)sch_param;
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace ldr */
} /* namespace exm */
