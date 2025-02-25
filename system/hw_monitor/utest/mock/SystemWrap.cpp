#include "SystemWrap.h"
#include "SystemWrap_priv.h"

using namespace bosch::hwmonitor::qnxinterface;
using namespace bosch::hwmonitor::dosinterface;
using namespace bosch::hwmonitor::pthread;

namespace bosch {
namespace hwmonitor {
namespace utils {

SystemWrapperPriv * wrapper = new SystemWrapperPriv;

SystemWrapper::SystemWrapper()
: priv(wrapper)
{}

SystemWrapper::~SystemWrapper()
{
    delete priv;
    priv = nullptr;
}

IPthread & SystemWrapper::thread()
{
    return priv->_thread;
}

ISystem & SystemWrapper::system()
{
    return priv->_system;
}
#ifdef QNX_VERSION
qnx_ipc_interface & SystemWrapper::ipc()
{
    return priv->_ipc;
}
#endif
dos_epl_interface & SystemWrapper::epl()
{
    return priv->_epl;
}

SystemWrapper &SystemWrapper::instance()
{
    static SystemWrapper ins;
    return ins;
}

} // utils
} // hwmonitor
} //bosch
