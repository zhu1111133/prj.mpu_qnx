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

ExMConfig myloader;

ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    (void)reg;
    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Make exmd find the ecucfg file via this hook
    char cwd_buffer[1024];
    getcwd(cwd_buffer, sizeof(cwd_buffer));
    std::string cwd(cwd_buffer);
    cwd.append("/");
    //setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/_test_bin_qnx_x86_64/VRTE_Q/ExM_ucm_trigger_QT/gen_A/", 1);
    
    // Don't change the scheduling parameters for the EM
    (void) sch_policy;
    (void) sch_param;
    return StdReturnType::NOT_APPLICABLE;
}

StdReturnType ExMConfig::join()
{
    return StdReturnType::OK;
}

StdReturnType ExMConfig::cancel()
{
    return StdReturnType::OK;
}

} /* namespace ldr */
} /* namespace exm */
