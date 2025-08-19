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

/// @file      ErrorConversion.cpp
/// @brief     Conversion functions for conversion between ARA error codes and internal states
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi

#include "ara_exec_state_client/ErrorConversion.hpp"

namespace ara
{

namespace exec
{

bool StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult res, ara::exec::ExecErrc& errc)
{
    // NOTE: As per AR2011, "kFailedUnexpectedTerminationOnEnter" should also be mapped
    // with StateClientResult. But currently Exm doesn't have respective implementation to capture it.
    // Tracked under PWI : 12187
    bool error = true;

    switch (res)
    {
        case bosch::vrte::exm::StateClientResult::OK:
            error = false;
            break;

        case bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED:
            errc = ara::exec::ExecErrc::kFailedUnexpectedTerminationOnEnter;
            break;

        case bosch::vrte::exm::StateClientResult::CANCELLED:
            errc = ara::exec::ExecErrc::kCancelled;
            break;

        case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            errc = ara::exec::ExecErrc::kCommunicationError; // SWS_EM_02297
            break;

        case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
            errc = ara::exec::ExecErrc::kInTransitionToSameState;
            break;

        case bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE:
            errc = ara::exec::ExecErrc::kAlreadyInState;
            break;

        case bosch::vrte::exm::StateClientResult::IN_ERROR_STATE:
            errc = ara::exec::ExecErrc::kFailedUnexpectedTerminationOnExit;
            break;

        case bosch::vrte::exm::StateClientResult::FAILED:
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

        case bosch::vrte::exm::StateClientResult::INVALID_TRANSITION:
            errc = ara::exec::ExecErrc::kInvalidTransition;
            break;

        default:
            // Do nothing
            break;
    }

    return error;
}

bool GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult res, ara::exec::ExecErrc& errc)
{
    bool error = true;

    switch (res)
    {
        case bosch::vrte::exm::StateClientResult::OK:
            error = false;
            break;
        case bosch::vrte::exm::StateClientResult::CANCELLED:
            errc = ara::exec::ExecErrc::kCancelled;
            break;

        case bosch::vrte::exm::StateClientResult::CHANNEL_ERROR:
            errc = ara::exec::ExecErrc::kCommunicationError;
            break;

        case bosch::vrte::exm::StateClientResult::STARTING_PROCESS_FAILED:
        case bosch::vrte::exm::StateClientResult::IN_ERROR_STATE:
        case bosch::vrte::exm::StateClientResult::FAILED:
            errc = ara::exec::ExecErrc::kFailed;
            break;

        case bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES:
        case bosch::vrte::exm::StateClientResult::TIMEOUT:
        case bosch::vrte::exm::StateClientResult::IN_TRANSITION:
        case bosch::vrte::exm::StateClientResult::ALREADY_IN_STATE:
        case bosch::vrte::exm::StateClientResult::INVALID_MESSAGE:
        case bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS:
        case bosch::vrte::exm::StateClientResult::INVALID_TRANSITION:
            errc = ara::exec::ExecErrc::kGeneralError;
            break;

        default:
            // Do nothing
            break;
    }

    return error;
}

} // namespace exec

} // namespace ara
