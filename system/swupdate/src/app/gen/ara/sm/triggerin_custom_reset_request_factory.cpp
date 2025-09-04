
#include "config/InstanceSpecCfg.hpp"
#include "triggerin_custom_reset_request_factory.h"

namespace ara {
namespace sm {

TriggerIn_Custom_Reset_RequestInstanceSpecMapping::TriggerIn_Custom_Reset_RequestInstanceSpecMapping()
{
}

void TriggerIn_Custom_Reset_RequestInstanceSpecMapping::Init()
{
    static TriggerIn_Custom_Reset_RequestInstanceSpecMapping TriggerIn_Custom_Reset_RequestSpecMapping;
}

} // namespace sm
} // namespace ara
