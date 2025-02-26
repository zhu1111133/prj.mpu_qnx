<#include "/copyright_header_template.ftl">
<#include "/function_template.ftl">

#include "ara/phm/health_channel_action/InstanceSpecifiers/hcrn_${entity.shortName?lower_case}.h"

namespace ara
{
namespace phm
{
namespace health_channel_action
{
namespace ${entity.shortName?lower_case}
{
namespace ${entity.rootSwComponent?lower_case}
{
${getSwComponentsCppFun(entity.phmHealthChannelRecoveryNotifySwComponents)}
} // namespace ${entity.rootSwComponent?lower_case}
} // namespace ${entity.shortName?lower_case}
} // namespace health_channel_action
} // namespace phm
} // namespace ara
