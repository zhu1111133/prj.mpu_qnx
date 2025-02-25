#include "dos_epl_interfaces.h"
#ifdef HW_J6
extern "C" {
#include "diaglib.h"
}
#endif

//using namespace bosch::hwmonitor::dosinterface;
namespace bosch {
namespace hwmonitor {
namespace dosinterface {

SS_ReturnType_t dos_epl_interface_impl::w_NvEplInit(void)
{
    //return NvEplInit();
    return SS_E_OK;
}

SS_ReturnType_t dos_epl_interface_impl::w_NvEpl_ReportError(const SS_ErrorReportFrame_t & ErrorReport)
{
    //return NvEpl_ReportError(ErrorReport);
    int16_t result = 0;
#ifdef HW_J6
    result = hb_diag_send_event(ErrorReport.ReporterId, ErrorReport.ErrorCode, ErrorReport.Error_Attribute);
#endif
    if(result == 0)
    {
        return SS_E_OK;
    }
    else
    {
        return SS_E_NOK;
    }
}
}
}
}
