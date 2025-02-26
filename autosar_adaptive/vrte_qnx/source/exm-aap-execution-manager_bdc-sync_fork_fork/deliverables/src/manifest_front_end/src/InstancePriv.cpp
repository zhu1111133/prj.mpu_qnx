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

/// @file      InstancePriv.cpp
/// @brief     Instance private Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#include "mfe/InstancePriv.hpp"

namespace exm
{
namespace mfe
{

/// @brief assigns the index in Database array
///    - resets the pipe fds
InstancePriv::InstancePriv() {}

/// @brief string comparison of the name provided with configured value
/// @param  name = name of the new instance to be created
/// @return 1 = name is matched <BR>
uint8_t InstancePriv::is_name_matching(const char* name)
{
    if (staticData.state_machine.get_state() != exm::ldr::InstanceState::EMPTY)
    {
        if (0 == strncmp(name, staticData.get_instance_name(), INSTANCE_NAME_SIZE))
        {
            return 1U;
        }
    }

    return 0U;
}

} /* namespace mfe */
} /* namespace exm */
