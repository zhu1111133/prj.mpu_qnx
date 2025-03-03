/*
 * dia_routines.h
 *
 *  Created on: Jan 9, 2019
 *      Author: gib2hi
 */

#ifndef __DIA_ROUTINES__
#define __DIA_ROUTINES__

#include <dia_core.h>
#include <gmock/gmock.h>
namespace dia {
namespace routines {

////////////////////////////////////////////////////////////////////////////////
//
// Defines
//
////////////////////////////////////////////////////////////////////////////////

constexpr uint8_t  DIA_C_U8_UDS_RTCTRL_ROUTINE_START          = 0x01U;
constexpr uint8_t  DIA_C_U8_UDS_RTCTRL_ROUTINE_STOP           = 0x02U;
constexpr uint8_t  DIA_C_U8_UDS_RTCTRL_ROUTINE_RESULT         = 0x03U;

constexpr uint8_t  DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE   = 0xFFU;
constexpr uint16_t DIA_C_U16_RTCTRL_TIMER_TIMEOUT_INFINITE    = 0xFFFFU;

typedef UID RoutineID;

////////////////////////////////////////////////////////////////////////////////
//
// Types
//
////////////////////////////////////////////////////////////////////////////////

// Enum that specifies the type of routine

enum class RoutineType
{
   UNKNOWN = 0,
   SHORT_TERM,
   LONG_TERM,
   COUNT
};

constexpr UID DIA_EN_RTCTRL_ID_UNKNOWN          = 0U;



// Enum that specifies who controls the signal. Either ECU itself or the tester

enum class RoutineStatus
{
   UNKNOWN = 0,
   IDLE,
   IN_PROGRESS,
   COMPLETED_AND_OK,
   COMPLETED_AND_NOK,
   ABORTED,
   TIMED_OUT,
   COUNT
};

// Enum that specifies if the remote control mode is controlled by a timer

enum class RoutineMonitoringMode
{
   UNDEFINED = 0,
   ENABLED,
   DISABLED,
   NOT_SUPPORTED,
   COUNT
};

// Enum that specifies the type of routine

enum class RoutineOption
{
   UNKNOWN = 0,
   START,
   STOP,
   RESULT_GET,
   COUNT
};


} // namespace routines
} // namespace dia
#endif /* __DIA_ROUTINES__ */
