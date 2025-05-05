#ifndef _DOS_EPL_TYPES_H_

#define _DOS_EPL_TYPES_H_

#include <stdint.h>
#include <stdbool.h>

/*=======================[type definitions]===================================*/
namespace bosch {
namespace hwmonitor {
namespace dosinterface {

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

enum class SS_ReturnType_t : int32_t
{
	SS_E_PAYLOAD_NULL  = -9, //payload is null      --J6
	SS_E_IOCTL_FAIL  = -4,   //osal_ioctl failed      --J6
    SS_E_OPENFD_FAIL = -3,   //open fd failed         --J6
    SS_E_PRECON = -2,        // invalid fchm code  --J6
    SS_E_NOK = -1,           // invalid parameter   --J6
    SS_E_OK  = 0
};

}
}
}
#endif // _DOS_EPL_TYPES_H_
