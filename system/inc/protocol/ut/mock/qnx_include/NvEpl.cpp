#include "NvEpl.h"

SS_ReturnType_t _nvepl_report_ret = SS_E_OK;

SS_ReturnType_t NvEplInit()
{
    return SS_E_OK;
}

SS_ReturnType_t NvEpl_ReportError(const SS_ErrorReportFrame_t ErrorReport)
{
    return _nvepl_report_ret;
}