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

#ifndef E2E_P04_H
#define E2E_P04_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#include "E2E.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
namespace platform {
namespace inc {

typedef uint8 Std_ReturnType;

/* TRACE[SWS_E2E_00337] */
typedef enum : uint8_t
{
    E2E_P04STATUS_OK            = 0x00U,
    E2E_P04STATUS_NONEWDATA     = 0x01U,
    E2E_P04STATUS_ERROR         = 0x02U,
    E2E_P04STATUS_REPEATED      = 0x08U,
    E2E_P04STATUS_OKSOMELOST    = 0x20U,
    E2E_P04STATUS_WRONGSEQUENCE = 0x40U
} E2E_P04CheckStatusType;

/* TRACE[SWS_E2E_00334] */
typedef struct
{
    uint32 DataID;                  /* system unique identifier */
    uint16 Offset;                  /* offset in bits of the header */
    uint16 MinDataLength;           /* minimum length of data in bits */
    uint16 MaxDataLength;           /* maximum length of data in bits */
    uint16 MaxDeltaCounter;         /* max allowed gap between 2 consecutive messages */
} E2E_P04ConfigType;

/* TRACE[SWS_E2E_00335] */
typedef struct
{
    uint16 Counter;
} E2E_P04ProtectStateType;

/* TRACE[SWS_E2E_00336] */
typedef struct
{
    E2E_P04CheckStatusType  Status;
    uint16                  Counter;
} E2E_P04CheckStateType;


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
/* TRACE[SWS_E2E_00373] */
extern Std_ReturnType E2E_P04ProtectInit(E2E_P04ProtectStateType *StatePtr);
/* TRACE[SWS_E2E_00338] */
extern Std_ReturnType E2E_P04Protect(const E2E_P04ConfigType *ConfigPtr, E2E_P04ProtectStateType *StatePtr,
                                     uint8 *DataPtr, uint16 Length);
extern Std_ReturnType E2E_P04ProtectNoCRC(const E2E_P04ConfigType *ConfigPtr, E2E_P04ProtectStateType *StatePtr,
                                        uint8 *DataPtr, uint16 Length);
                                
/* TRACE[SWS_E2E_00350] */
extern Std_ReturnType E2E_P04CheckInit(E2E_P04CheckStateType *StatePtr);
/* TRACE[SWS_E2E_00339] */
extern Std_ReturnType E2E_P04Check(const E2E_P04ConfigType *ConfigPtr, E2E_P04CheckStateType *StatePtr,
                                   const uint8 *DataPtr, uint16 Length);
extern Std_ReturnType E2E_P04CheckNoCRC(const E2E_P04ConfigType *ConfigPtr, E2E_P04CheckStateType *StatePtr,
                                        const uint8 *DataPtr, uint16 Length);
// extern E2E_PCheckStatusType E2E_P04MapStatusToSM(Std_ReturnType CheckReturn, E2E_P04CheckStatusType Status);

}
}
/* E2E_P04_H */
#endif
