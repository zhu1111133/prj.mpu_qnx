#ifndef _DOS_EPL_INTERFACE_H_
#define _DOS_EPL_INTERFACE_H_ /*PRQA S 5003, 1012 EOF*/

#ifndef UNITTEST
//#include <NvEpl.h> //here is not for J6E
#else
#include "dos_epl_types.h"
#endif
//for debug
#include "dos_epl_types.h"

namespace bosch {
namespace hwmonitor {
namespace dosinterface {
class dos_epl_interface
{
public:
    virtual ~dos_epl_interface() = default;

    virtual SS_ReturnType_t w_NvEplInit(void) = 0;
    virtual SS_ReturnType_t w_NvEpl_ReportError(const SS_ErrorReportFrame_t & ErrorReport) = 0;
};

class dos_epl_interface_impl : public dos_epl_interface
{
public:
    SS_ReturnType_t w_NvEplInit(void) override;
    SS_ReturnType_t w_NvEpl_ReportError(const SS_ErrorReportFrame_t & ErrorReport) override;

};
}
}
}
#endif // _DOS_EPL_INTERFACE_H_
