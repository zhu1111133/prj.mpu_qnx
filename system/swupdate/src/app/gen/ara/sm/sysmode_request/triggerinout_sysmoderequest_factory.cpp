
#include "config/InstanceSpecCfg.hpp"
#include "triggerinout_sysmoderequest_factory.h"

namespace ara {
namespace sm {
namespace sysmode_request {

TriggerInOut_SysModeRequestInstanceSpecMapping::TriggerInOut_SysModeRequestInstanceSpecMapping()
{
}

void TriggerInOut_SysModeRequestInstanceSpecMapping::Init()
{
    static TriggerInOut_SysModeRequestInstanceSpecMapping TriggerInOut_SysModeRequestSpecMapping;
}

} // namespace sysmode_request
} // namespace sm
} // namespace ara
