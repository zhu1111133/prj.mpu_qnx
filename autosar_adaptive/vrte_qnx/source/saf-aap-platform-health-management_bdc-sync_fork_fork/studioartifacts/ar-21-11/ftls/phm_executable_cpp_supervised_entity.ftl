<#include "/copyright_header_template.ftl">
<#include "/function_template.ftl">

#include "ara/phm/supervised_entities/InstanceSpecifiers/se_${entity.shortName?lower_case}.h"
#include "ara/core/string_view.h"

namespace ara
{
namespace phm
{
namespace supervised_entities
{
namespace ${entity.shortName?lower_case}
{
namespace ${entity.rootSwComponent?lower_case}
{
${getSwComponentsCppFun(entity.phmSupervisedEntitySwComponents)}
} // namespace ${entity.rootSwComponent?lower_case}
} // namespace ${entity.shortName?lower_case}
} // namespace supervised_entities
} // namespace phm
} // namespace ara

