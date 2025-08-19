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

#include "testhelper.hpp"

namespace exm
{
namespace ldr
{

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    (void)reg;

    // Check the scheduling parameters of the ExM itself
    if(checkScheduling(EXM_POLICY,EXM_PRIORITY) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Make exmd find the ecucfg file via this hook
    char cwd_buffer[1024];
    getcwd(cwd_buffer, sizeof(cwd_buffer));
    std::string cwd(cwd_buffer);
    cwd.append("/");
    //setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd.c_str(), 1);

    // Scheduling policy of the EM
    sch_policy = EXM_POLICY;
    // Priority of the EM
    sch_param.sched_priority = EXM_PRIORITY;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::OK;
}

} /* namespace ldr */
} /* namespace exm */
