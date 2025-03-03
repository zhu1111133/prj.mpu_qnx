<#include "/copyright_header_template.ftl">
<#include "/function_template.ftl">

#include "ara/phm/health_channels/InstanceSpecifiers/hc_${entity.shortName?lower_case}.h"

namespace ara
{
namespace phm
{
namespace health_channels
{
namespace ${entity.shortName?lower_case}
{
namespace ${entity.rootSwComponent?lower_case}
{
${getSwComponentsCppFun(entity.phmHealthChannelSwComponents)}
} // namespace ${entity.rootSwComponent?lower_case}
} // namespace ${entity.shortName?lower_case}
} // namespace health_channels
} // namespace phm
} // namespace ara
