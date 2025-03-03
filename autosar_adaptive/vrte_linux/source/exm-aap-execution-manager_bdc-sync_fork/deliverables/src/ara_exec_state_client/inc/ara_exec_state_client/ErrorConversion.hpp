//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Notificators.hpp
/// @brief     Declarations of Notificator classes to service Get&Set State requests
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe

#ifndef ERRORCONVERSION_LIBRBARAEXECSTATECLIENT_HPP
#define ERRORCONVERSION_LIBRBARAEXECSTATECLIENT_HPP

#include "ara/exec/state_client.h"
// #include "bosch/vrte/exm/StateClientResult.hpp"
#include "../../../../inc/bosch/vrte/exm/StateClientResult.hpp"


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


} // namespace ara

} // namespace exec


#endif // ERRORCONVERSION_LIBRBSTATECLIENTR1911_H