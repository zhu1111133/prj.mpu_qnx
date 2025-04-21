#include "dos_epl_interfaces.h"
#ifdef HW_J6
extern "C" {
#include "diaglib.h"
}
#endif

//using namespace bosch::hwmonitor::dosinterface;
/* PRQA S 4117  EOF #RB_DEVIATION_qacpp_4117  pass as value*/

namespace bosch {
namespace hwmonitor {
namespace dosinterface {

SS_ReturnType_t dos_epl_interface_impl::w_NvEplInit(void)
{
    //return NvEplInit();
    return SS_ReturnType_t::SS_E_OK;
}

SS_ReturnType_t dos_epl_interface_impl::w_NvEpl_ReportError(const SS_ErrorReportFrame_t & ErrorReport)
{
    //return NvEpl_ReportError(ErrorReport);
    int32_t result = 0;
	SS_ReturnType_t ret = SS_ReturnType_t::SS_E_OK;

    auto event_id = static_cast<uint16_t>(ErrorReport.ErrorCode);
    auto event_status = static_cast<uint8_t>(ErrorReport.Error_Attribute);
#ifdef HW_J6
    result = hb_diag_send_event(ErrorReport.ReporterId, event_id, event_status);  
#endif

    ret = static_cast<SS_ReturnType_t>(result);
    return ret;
}
}
}
}
