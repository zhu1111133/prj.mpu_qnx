
#include "config/InstanceSpecCfg.hpp"
#include "secmanagerinterface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace sec_manager {

SecManagerInterfaceInstanceSpecMapping::SecManagerInterfaceInstanceSpecMapping()
{
}

void SecManagerInterfaceInstanceSpecMapping::Init()
{
    static SecManagerInterfaceInstanceSpecMapping SecManagerInterfaceSpecMapping;
}

} // namespace sec_manager
} // namespace wave3
} // namespace bosch
} // namespace com
