/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ROUTINES_UTESTS_DIA_UT_ROUTINE_CTRL_EXECUTE_H_INCLUDED
#define DIA_PLUGIN_ROUTINES_UTESTS_DIA_UT_ROUTINE_CTRL_EXECUTE_H_INCLUDED

#include <dia_RoutineCtrlExecuteSystemCommand.h>

namespace dia {

namespace routines {

using ConfigBits = RoutineCtrlExecuteSystemCommand::ConfigBits;

static constexpr uint8_t UDS_COMPLETED_AND_OK { 0U };
static constexpr uint8_t UDS_COMPLETED_AND_NOK { 1U };
static constexpr uint8_t UDS_IN_PROGRESS { 3U };
static constexpr uint8_t UDS_STOPPED { 4U };

} //namespace routines

} //namespace dia

#endif // DIA_PLUGIN_ROUTINES_UTESTS_DIA_UT_ROUTINE_CTRL_EXECUTE_H_INCLUDED
