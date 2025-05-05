#include "FaultInjection.h"

using namespace ara::log; /*PRQA S 2519, 4117 EOF*/

namespace bosch {
namespace hwmonitor {
namespace injection {

FaultInjection::FaultInjection(uint32_t moduleId, uint32_t submoduleId, const std::string &ctxDesc)
: common::HWMObject{ctxDesc}
, _moduleId{moduleId}, _submoduleId{submoduleId}
{}

ReturnVal FaultInjection::checkModuleId(uint32_t idx)
{
    auto r = getModuleId(idx) == _moduleId && getSubModuleId(idx) == _submoduleId
        ? ReturnVal::OK : ReturnVal::Unsupported;

    std::ignore = printf("checkModuleId idx: 0x%x modId: 0x%x subId: 0x%x mid: 0x%x sid: 0x%x ret: %d\n",
        idx, _moduleId, _submoduleId, getModuleId(idx), getSubModuleId(idx), static_cast<int32_t>(r));
    return r;
}



} // namespace injection
} // namespace hwmonitor
} // namespace bosch

