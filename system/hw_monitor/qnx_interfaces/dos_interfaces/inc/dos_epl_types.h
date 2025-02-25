#ifndef _DOS_EPL_TYPES_H_

#define _DOS_EPL_TYPES_H_

#include <stdint.h>
#include <stdbool.h>

/*=======================[type definitions]===================================*/

/*type defination for error reporting*/
typedef struct
{
    uint32_t ErrorCode ; //equal to event_id
    uint32_t Error_Attribute ; //equal to event_status
    uint32_t timestamp ;
    uint16_t ReporterId ;  //equal to module_id
} SS_ErrorReportFrame_t;

typedef struct
{
    SS_ErrorReportFrame_t ErrorReportFrame;
    uint16_t SystemFailureId;
    uint8_t MaturationState;
} SS_NvSehCriticalFailure_t;

typedef enum
{
    SS_E_PRECON = -2, // invalid parameter
    SS_E_NOK = -1,    //invalid fchm code
    SS_E_OK  = 0
} SS_ReturnType_t;

#endif // _DOS_EPL_TYPES_H_
