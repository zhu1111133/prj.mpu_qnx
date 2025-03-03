#ifndef _UT_NV_EPL_
#define _UT_NV_EPL_

#include <cstdint>

typedef enum
{
  SS_E_PRECON = -2,
  SS_E_NOK = -1,
  SS_E_OK  = 0
}SS_ReturnType_t;

typedef struct
{
 uint32_t ErrorCode ;
 uint32_t Error_Attribute ;
 uint32_t timestamp ;
 uint16_t ReporterId ;
}SS_ErrorReportFrame_t;

extern SS_ReturnType_t _nvepl_report_ret;
extern SS_ReturnType_t NvEplInit();
extern SS_ReturnType_t NvEpl_ReportError(const SS_ErrorReportFrame_t ErrorReport);

#endif