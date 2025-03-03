#ifndef _DOS_EPL_INTERFACE_MOCK_H_
#define _DOS_EPL_INTERFACE_MOCK_H_

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "dos_epl_interfaces.h"
namespace bosch {
namespace hwmonitor {
namespace dosinterface {

class dos_epl_interface_mock : public dos_epl_interface
{
public:
    MOCK_METHOD(SS_ReturnType_t, w_NvEplInit, (), (override));
    MOCK_METHOD(SS_ReturnType_t, w_NvEpl_ReportError, (const SS_ErrorReportFrame_t &), (override));
};
}
}
}
#endif // _DOS_EPL_INTERFACE_MOCK_H_
