//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ErrorConversion.cpp
/// @brief     Conversion functions for conversion between ARA error codes and internal states
/// @copyright Robert Bosch GmbH  2020
/// @author    crg2fe


#include "ara_exec_state_client/ErrorConversion.hpp"

namespace ara
{

namespace exec
{

bool StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult res, ara::exec::ExecErrc& errc)
{
    bool error = true;

    switch(res)
    {
        case bosch::vrte::exm::StateClientResult::OK:
            error = false;
        break;

        case bosch::vrte::exm::StateClientResult::CANCELLED:
            errc = ara::exec::ExecErrc::kCancelled;
        break;

        case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            errc = ara::exec::ExecErrc::kCommunicationError;    // SWS_EM_02297?
        break;

        case bosch::vrte::exm::StateClientResult::FAILED:
        case bosch::vrte::exm::StateClientResult::IN_ERROR_STATE:
        case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            errc = ara::exec::ExecErrc::kFailed;
        break;

        case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
        case bosch::vrte::exm::StateClientResult::TIMEOUT:
        case bosch::vrte::exm::StateClientResult::INVALID_MESSAGE:
            errc = ara::exec::ExecErrc::kGeneralError;
        break;

        case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
            errc = ara::exec::ExecErrc::kInvalidArguments;
        break;
        
        default:
            // Do nothing
        break;
    }
    
    return error;
}


} // namespace ara

} // namespace exec