#include "EplReporter.h"
#include "SystemWrap.h"
#include "Log.h"

using namespace bosch::hwmonitor::utils;/*PRQA S 2519 EOF*/
namespace bosch {
namespace hwmonitor {
namespace common {

EPLReporter::EPLReporter(uint16_t reportId)
    : HWMObject("EPLReporter"), _reportId(reportId)
{
}

int32_t EPLReporter::report(uint32_t code, uint32_t attr)
{
    int32_t ret = 0;
#if 1 //here is for Nvidia
    SS_ReturnType_t lRet ;
    SS_ErrorReportFrame_t lErrReport ;

    lErrReport.ReporterId = _reportId;
    lErrReport.ErrorCode = code;
    lErrReport.Error_Attribute = attr;
    lErrReport.timestamp = getTimestamp();

    lRet = WARP.epl().w_NvEpl_ReportError(lErrReport);

    if( SS_E_OK == lRet )
    {
        LogI( "Reported SW Error [ReporterId: 0x%04X, ErrorCode: 0x%04X, Attribute: 0x%08X]",
              lErrReport.ReporterId, lErrReport.ErrorCode, lErrReport.Error_Attribute);
    }
    else
    {
        LogE("Fail to report SW Error [ReporterId: 0x%04X, ErrorCode: 0x%04X, Attribute: 0x%08X] ret: %d",
             lErrReport.ReporterId, lErrReport.ErrorCode, lErrReport.Error_Attribute, ret);
    }
    return lRet;
#endif
#ifdef HW_J6
    //ret = hb_diag_send_event(0x1000, 0x0001, EventStaFail);
    //ret = hb_diag_send_event(0x1000, 0x0001, 2);
#endif
    return ret;
}

uint32_t EPLReporter::getTimestamp() /*PRQA S 4212 ++*/
{
    uint64_t clk = WARP.system().w_ClockCycles();
    return static_cast<uint32_t>(clk);
}

} // namespace common
} // namespace hwmonitor
} // namespace bosch
