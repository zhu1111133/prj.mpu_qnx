//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateMachine.cpp
/// @brief     State Machine Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author

#include "../inc/ldr/StateMachine.hpp"

namespace exm
{
namespace ldr
{

StateMachine::StateMachine()
    : state(InstanceState::EMPTY), error_code(ErrorCodeInstance::ERROR_NONE)
{
}

/// @brief  Sets the requested state if possible
///    - sets in the internal state variable
/// @param  state_ = requested state
/// @return  0 = success <BR>
///         -1 = failed
int8_t StateMachine::set_state(InstanceState state_)
{
    int8_t ret = 0;

    /* Check if the previous state is proper */
    switch (state_)
    {
        case InstanceState::EMPTY:
        {
            /* going to empty state is not allowed. perhaps in future for installation failure */
            {
                log::Log(Severity::ERROR,
                    "error state_=%d, state=%d", static_cast<Integer>(state_), static_cast<Integer>(state));
                ret = -1;
            }
            break;
        }

        case InstanceState::INSTALLING:
        {
            if (state != InstanceState::EMPTY)
            {
                ret = -1;
            }
            break;
        }

        case InstanceState::INSTALLED:
        {
            /* atm we are taking care of ARA applications only.
             */
            if (state != InstanceState::INSTALLING)
            {
                log::Log(Severity::ERROR,
                    "error state_=%d, state=%d", static_cast<Integer>(state_), static_cast<Integer>(state));
                ret = -1;
            }

            break;
        }

        case InstanceState::PREVIOUSLY_REMOVED: 
        {
            // we cannot set to previously removed if its not even installed yet
            if(state != InstanceState::INSTALLED){
                log::Log(Severity::ERROR,
                    "error state_=%d, state=%d", static_cast<Integer>(state_), static_cast<Integer>(state));
                ret = -1;
            }
            break;
        }

        case InstanceState::ERROR:
        {
            /* No previous state check necessary. Error state should be allowed to be reached from
             * anywhere */
            if (error_code == ErrorCodeInstance::ERROR_NONE)
            {
                log::Log(Severity::ERROR, "error code is not set before entering ERROR state");
                ret = -1;
            }
            break;
        }

        default:
        {
            log::Log(Severity::ERROR, "Invalid state passed");
            ret = -1;
            break;
        }
    }

    /* reset error code while leaving the error state */
    if ((state == InstanceState::ERROR) && (state_ != InstanceState::ERROR)) // Not covered: The fourth branch is non-existent in practice.
    {
        error_code = ErrorCodeInstance::ERROR_NONE;
    }

    /* set the current state */
    if (ret == 0)
    {
        state = state_;
    }

    return ret;
}

} /* namespace mfe */
} /* namespace exm */
