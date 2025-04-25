#include "EplReporter.h"
#include "SystemWrap.h"
#include "Log.h"

using namespace bosch::hwmonitor::utils;/*PRQA S 2519, 4117, 4143 EOF*/
using namespace bosch::hwmonitor::dosinterface;

namespace bosch {
namespace hwmonitor {
namespace common {

EPLReporter::EPLReporter(uint16_t reportId)
    : HWMObject{"EPLReporter"}, _reportId{reportId}
{
}

int32_t EPLReporter::report(uint32_t code, uint32_t attr)
{
    int32_t ret = 0;

    SS_ReturnType_t lRet{SS_ReturnType_t::SS_E_NOK} ;
    SS_ErrorReportFrame_t lErrReport ;

    lErrReport.ReporterId = _reportId;
    lErrReport.ErrorCode = code;
    lErrReport.Error_Attribute = attr;
    lErrReport.timestamp = getTimestamp();

    lRet = WARP.epl().w_NvEpl_ReportError(lErrReport);

	ret = static_cast<int32_t>(lRet);
	LogW() << "Send faultInjection error code done, result: " << ret;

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
