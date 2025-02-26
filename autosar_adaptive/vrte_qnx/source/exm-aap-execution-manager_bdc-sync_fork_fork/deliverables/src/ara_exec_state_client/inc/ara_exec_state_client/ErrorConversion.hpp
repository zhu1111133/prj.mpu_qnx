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
//
/// @file      Notificators.hpp
/// @brief     Declarations of Notificator classes to service Get&Set State requests
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    crg2fe

#ifndef ERRORCONVERSION_LIBRBARAEXECSTATECLIENT_HPP
#define ERRORCONVERSION_LIBRBARAEXECSTATECLIENT_HPP

#include "ara/exec/state_client.h"
#include "bosch/vrte/exm/StateClientResult.hpp"

namespace ara
{

namespace exec
{

/// @brief Conversion from StateClientResult to ara ExecErrc
///
/// @traceid{SWS_EM_02314}@tracestatus{implemented}
/// @uptrace{RS_EM_00101}
/// If StateClientResult contains an error, return true and set errc to a matching error code
/// If StateClientResult contains OK, return false and don't change errc
bool StateClientResultToExecErrc(bosch::vrte::exm::StateClientResult res, ara::exec::ExecErrc& errc);

/// @brief Conversion from GetInitialMachineStateResult to ara ExecErrc
///
/// @traceid{SWS_EM_02279}@tracestatus{implemented}
/// @uptrace{RS_EM_00101}
/// This function is an error mapping used only in GetInitialMachineStateTransitionResult.
/// In kFailed, failed errors are mapped after state transitions.
/// kGeneralError maps other errors.
bool GetInitialMachineStateResultToExecErrc(bosch::vrte::exm::StateClientResult res, ara::exec::ExecErrc& errc);

} // namespace exec

} // namespace ara

#endif // ERRORCONVERSION_LIBRBARAEXECSTATECLIENT_HPP