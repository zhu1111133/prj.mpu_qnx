#ifndef _SYSTEM_WRAPPER_PRIV_H_
#define _SYSTEM_WRAPPER_PRIV_H_

#include "SystemMock.h"
#include "qnx_ipc_interface_mock.h"
#include "pthread_interface_mock.h"
#include "dos_epl_interface_mock.h"

using namespace bosch::hwmonitor::pthread;
using namespace bosch::hwmonitor::dosinterface;
using namespace bosch::hwmonitor::qnxinterface;

namespace bosch {
namespace hwmonitor {
namespace utils {

class SystemWrapperPriv
{
public:
    SystemWrapperPriv() = default;
    virtual ~SystemWrapperPriv() = default;


    PthreadMock _thread;
    SystemMock _system;
    qnx_ipc_interface_mock _ipc;
    dos_epl_interface_mock _epl;
};

extern SystemWrapperPriv * wrapper;

} // utils
} // hwmonitor
} //bosch

#endif //
