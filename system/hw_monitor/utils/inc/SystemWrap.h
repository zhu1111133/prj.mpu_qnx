#ifndef HWMON_SYSTEM_WRAPPER_H
#define HWMON_SYSTEM_WRAPPER_H /*PRQA S 5003 EOF*/
#ifdef QNX_VERSION
#include "qnx_ipc_interfaces.h"
#endif
#include "dos_epl_interfaces.h"
#include "pthread_interface.h"
#include "ISystem.h"

namespace bosch {
namespace hwmonitor {
namespace utils {


class SystemWrapperPriv;
class SystemWrapper
{
public:
    SystemWrapper();
    virtual ~SystemWrapper();

    ISystem & system();
	//comment for debug
	#ifdef QNX_VERSION
    bosch::hwmonitor::qnxinterface::qnx_ipc_interface & ipc();
    #endif
    bosch::hwmonitor::pthread::IPthread & thread();
    bosch::hwmonitor::dosinterface::dos_epl_interface &epl();

    static SystemWrapper &instance();

private:
    SystemWrapperPriv *priv;

    SystemWrapper(const SystemWrapper&) = delete;
    SystemWrapper &operator=(const SystemWrapper&) = delete;
};

} // utils
} // hwmonitor
} // bosch

#define WARP bosch::hwmonitor::utils::SystemWrapper::instance()

#endif // _HWMON_SYSTEM_WRAPPER_H_
