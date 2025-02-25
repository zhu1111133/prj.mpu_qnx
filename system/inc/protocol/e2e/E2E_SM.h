/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2022 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef E2E_SM_H
#define E2E_SM_H

#include "Std_Types.h"

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
namespace platform {
namespace inc {
/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

typedef enum : uint8_t
{
    E2E_P_OK            = 0x00U,
    E2E_P_REPEATED      = 0x01U,
    E2E_P_WRONGSEQUENCE = 0x02U,
    E2E_P_ERROR         = 0x03U,
    E2E_P_NOTAVAILABLE  = 0x04U,
    E2E_P_NONEWDATA     = 0x05U
} E2E_PCheckStatusType;

/* TRACE[SWS_E2E_00342] */
typedef struct
{
    uint8    WindowSize;           /* Size of the monitoring window for the state machine */
    uint8    MinOkStateInit;
    uint8    MaxErrorStateInit;
    uint8    MinOkStateValid;
    uint8    MaxErrorStateValid;
    uint8    MinOkStateInvalid;
    uint8    MaxErrorStateInvalid;
} E2E_SMConfigType;

/* TRACE[SWS_E2E_00344] */
typedef enum : uint8_t
{
    E2E_SM_VALID    = 0x00U,
    E2E_SM_DEINIT   = 0x01U,
    E2E_SM_NODATA   = 0x02U,
    E2E_SM_INIT     = 0x03U,
    E2E_SM_INVALID  = 0x04U
} E2E_SMStateType;

/* TRACE[SWS_E2E_00343] */
typedef struct
{
    uint8*          ProfileStatusWindow;
    uint8           WindowTopIndex;
    uint8           OkCount;
    uint8           ErrorCount;
    E2E_SMStateType SMState;
} E2E_SMCheckStateType;

}
}

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * External declarations
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/

/* E2E_SM_H */
#endif
