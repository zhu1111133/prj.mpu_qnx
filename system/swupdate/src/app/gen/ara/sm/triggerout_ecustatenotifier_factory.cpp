
#include "config/InstanceSpecCfg.hpp"
#include "triggerout_ecustatenotifier_factory.h"

namespace ara {
namespace sm {

TriggerOut_EcuStateNotifierInstanceSpecMapping::TriggerOut_EcuStateNotifierInstanceSpecMapping()
{
}

void TriggerOut_EcuStateNotifierInstanceSpecMapping::Init()
{
    static TriggerOut_EcuStateNotifierInstanceSpecMapping TriggerOut_EcuStateNotifierSpecMapping;
}

} // namespace sm
} // namespace ara
