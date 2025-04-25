
#include "config/InstanceSpecCfg.hpp"
#include "sysinfointerface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace sysinfo {

SysInfoInterfaceInstanceSpecMapping::SysInfoInterfaceInstanceSpecMapping()
{
}

void SysInfoInterfaceInstanceSpecMapping::Init()
{
    static SysInfoInterfaceInstanceSpecMapping SysInfoInterfaceSpecMapping;
}

} // namespace sysinfo
} // namespace wave3
} // namespace bosch
} // namespace com
