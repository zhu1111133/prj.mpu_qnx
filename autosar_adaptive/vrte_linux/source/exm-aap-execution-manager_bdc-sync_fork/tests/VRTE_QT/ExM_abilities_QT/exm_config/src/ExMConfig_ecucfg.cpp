//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    if(secpolFileHandler == nullptr)
    {
        printf("Failed to open a policy file\n");
        return StdReturnType::GENERAL_ERROR;
    }
    uint32_t exmSecPolTypeId = secpol_type_id();
    const char* exmSecPolTypeName = secpol_get_type_name(secpolFileHandler, exmSecPolTypeId);
    FILE* file = fopen("EXM_SecPol.txt", "w");
    if (fputs(exmSecPolTypeName, file) < 0) { return StdReturnType::GENERAL_ERROR; };
    if (fclose(file) < 0) { return StdReturnType::GENERAL_ERROR; };
    secpol_close(secpolFileHandler);

    (void)reg;
    return StdReturnType::OK;
}

StdReturnType MyLoader::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Make exmd find the ecucfg file via this hook
    char cwd_buffer[1024];
    getcwd(cwd_buffer, sizeof(cwd_buffer));
    std::string cwd(cwd_buffer);
    cwd.append("/");
    //setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd.c_str(), 1);
    
    // Don't change the scheduling parameters for the EM
    (void) sch_policy;
    (void) sch_param;
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace ldr */
} /* namespace exm */
