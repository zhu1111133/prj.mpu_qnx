<#include "/copyright_header_template.ftl">

#ifndef ARA_PHM_HEALTH_CHANNELS_${entity.shortName?upper_case}_H
#define ARA_PHM_HEALTH_CHANNELS_${entity.shortName?upper_case}_H

#include <cstdint>

<#if entity.symbolProps?has_content>

 <#list entity.symbolProps as symbol>
namespace ${symbol?lower_case}
{
 </#list>
</#if>

namespace ${entity.shortName?lower_case}
{
${getHealthStatus()}
} // namespace ${entity.shortName?lower_case}
 <#if entity.symbolProps?has_content>
 <#list entity.symbolProps?reverse as symbol>
} // namespace ${symbol}
</#list>
</#if>

#endif // ARA_PHM_HEALTH_CHANNELS_${entity.shortName?upper_case}_H

<#function getHealthStatus>
<#assign healthStatusContent="">
<#if entity.status?has_content>
<#assign healthStatusContent+="\n">
<#assign healthStatusContent+="// HealthStatus for HealthChannel: ${entity.shortName?lower_case}\n">
<#assign healthStatusContent+="enum class HealthStatuses : uint32_t\n">
<#assign healthStatusContent+="{\n    ">
 <#list entity.status?sort_by("statusId") as status>
 <#assign healthStatusContent+=status.shortName+" = "+status.statusId?c+"U">
<#if entity.status?size-1!=status_index>
<#assign healthStatusContent+=",\n    ">
</#if>
 </#list>
<#assign healthStatusContent+="\n">
<#assign healthStatusContent+="};">
<#assign healthStatusContent+="\n">
</#if>
<#return healthStatusContent>
</#function>