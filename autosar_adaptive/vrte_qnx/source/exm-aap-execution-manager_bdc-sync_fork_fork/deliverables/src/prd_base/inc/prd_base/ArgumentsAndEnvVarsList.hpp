//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file        ArgumentsAndEnvVarsList.hpp
/// @brief       Base class that tracks the termination and internal state of process
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author      

#ifndef _ARGUMENTSANDENVVARSLIST_HPP_INCLUDED
#define _ARGUMENTSANDENVVARSLIST_HPP_INCLUDED

#include "utils/vector.hpp"
#include "utils/PrimaryConfig.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "ProcessDriverConfig.hpp"

namespace exm 
{
namespace prd 
{
    /// @brief Structure that holds the arguments and environment variables for spawning
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class, not
    * mentioning struct.", false); */
    struct ListEnvVariablesAndArguments
    {
        utils::vector<const char*, MAX_ENVS + MAX_FD_PIPE + 1U> pEnvVars{};
        utils::vector<const char*, utils::MAX_ARGUMENTS + 1U> pOptions{};
        cfgldr::IConfigLoaderDriver::EnvVars envVars;
        cfgldr::IConfigLoaderDriver::Options options;
    };
}
}
#endif