//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      InstancePriv.cpp
/// @brief     Instance private Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author

#include "mfe/InstancePriv.hpp"

namespace exm
{
namespace mfe
{

/// @brief assigns the index in Database array
///    - resets the pipe fds
InstancePriv::InstancePriv()
{
}



/// @brief string comparison of the name provided with configured value
/// @param  name = name of the new instance to be created
/// @return 1 = name is matched <BR>
uint8_t InstancePriv::is_name_matching(const char* name)
{
    if( staticData.state_machine.get_state() != exm::ldr::InstanceState::EMPTY )
    {
        if(0 == strncmp(name, staticData.get_instance_name(), INSTANCE_NAME_SIZE ))
        {
            return 1U;
        }
    }

    return 0U;
}

} /* namespace mfe */
} /* namespace exm */
