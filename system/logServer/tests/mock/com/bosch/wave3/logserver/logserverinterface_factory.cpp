
#include "config/InstanceSpecCfg.hpp"
#include "logserverinterface_factory.h"

namespace com {
namespace bosch {
namespace wave3 {
namespace logserver {

LogServerInterfaceInstanceSpecMapping::LogServerInterfaceInstanceSpecMapping()
{
}

void LogServerInterfaceInstanceSpecMapping::Init()
{
    static LogServerInterfaceInstanceSpecMapping logServerInterfaceSpecMapping;
}

} // namespace logserver
} // namespace wave3
} // namespace bosch
} // namespace com
