<#include "/copyright_header_template.ftl">
<#include "/function_template.ftl">

#include "ara/phm/recovery_action/InstanceSpecifiers/sern_${entity.shortName?lower_case}.h"
#include "ara/core/string_view.h"

namespace ara
{
namespace phm
{
namespace recovery_action
{
namespace ${entity.shortName?lower_case}
{
namespace ${entity.rootSwComponent?lower_case}
{
${getSwComponentsCppFun(entity.phmSupervisedEntityRecoveryNotifySwComponents)}
} // namespace ${entity.rootSwComponent?lower_case}
} // namespace ${entity.shortName?lower_case}
} // namespace recovery_action
} // namespace phm
} // namespace ara
