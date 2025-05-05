#include "SystemWrap.h"

#include "System.h"

//using namespace bosch::hwmonitor::sysapi;

namespace bosch {
namespace hwmonitor {
namespace utils {
static SystemWrapper ins{};
class SystemWrapperPriv /*PRQA S 2609, 4619 EOF*/
{
public:
    SystemWrapperPriv() = default;

    SystemWrapperPriv(const SystemWrapperPriv&) = delete;
    SystemWrapperPriv &operator=(const SystemWrapperPriv&) = delete;

    bosch::hwmonitor::pthread::PThread _thread;
    bosch::hwmonitor::sysapi::System _system;
	//comment for debug
	#ifdef QNX_VERSION
    bosch::hwmonitor::qnxinterface::qnx_ipc_interface_impl _ipc;
    #endif
    bosch::hwmonitor::dosinterface::dos_epl_interface_impl _epl;

};



SystemWrapper::SystemWrapper()
: priv(new SystemWrapperPriv{})
{}

SystemWrapper::~SystemWrapper()
{
    delete priv;
    priv = nullptr;
}

bosch::hwmonitor::pthread::IPthread & SystemWrapper::thread() /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
{
    return priv->_thread;
}

ISystem & SystemWrapper::system() /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
{
    return priv->_system;
}
#ifdef QNX_VERSION
bosch::hwmonitor::qnxinterface::qnx_ipc_interface & SystemWrapper::ipc() /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
{
    return priv->_ipc;
}
#endif
bosch::hwmonitor::dosinterface::dos_epl_interface & SystemWrapper::epl() /* PRQA S 4211 EOF #RB_DEVIATION_PJ-W3_qacpp_4211 */
{
    return priv->_epl;
}

SystemWrapper &SystemWrapper::instance()
{
    //static SystemWrapper ins;
    return ins;
}

} // utils
} // hwmonitor
} //bosch
