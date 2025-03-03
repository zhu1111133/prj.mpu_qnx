<#include "/copyright_header_template.ftl">
<#include "/function_template.ftl">

#ifndef ARA_PHM_RECOVERY_ACTION_${entity.shortName?upper_case}_H
#define ARA_PHM_RECOVERY_ACTION_${entity.shortName?upper_case}_H

#include "ara/core/instance_specifier.h"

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
${getSwComponentsHppFun(entity.phmSupervisedEntityRecoveryNotifySwComponents)}
} // namespace ${entity.rootSwComponent?lower_case}
} // namespace ${entity.shortName?lower_case}
} // namespace recovery_action
} // namespace phm
} // namespace ara

#endif // ARA_PHM_RECOVERY_ACTION_${entity.shortName?upper_case}_H