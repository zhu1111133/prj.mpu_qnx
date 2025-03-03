<#include "/copyright_header_template.ftl">

#ifndef ARA_PHM_SUPERVISED_ENTITIES_${entity.shortName?upper_case}_H
#define ARA_PHM_SUPERVISED_ENTITIES_${entity.shortName?upper_case}_H

#include <cstdint>

<#if entity.symbolProps?has_content>

 <#list entity.symbolProps as symbol>
namespace ${symbol?lower_case}
{
 </#list>
</#if>

namespace ${entity.shortName?lower_case}
{
${getCheckPoints()}
} // namespace ${entity.shortName?lower_case}
<#if entity.symbolProps?has_content>
<#list entity.symbolProps?reverse as symbol>
} // namespace ${symbol}
</#list>
</#if>

#endif // ARA_PHM_SUPERVISED_ENTITIES_${entity.shortName?upper_case}_H


<#function getCheckPoints>
<#assign checkPointContent="">
<#if entity.checkPoints?has_content>
<#assign checkPointContent+="\n">
<#assign checkPointContent+="// Checkpoints for SupervisedEntity: ${entity.shortName?lower_case}\n">
<#assign checkPointContent+="enum class Checkpoints : uint32_t\n">
<#assign checkPointContent+="{\n    ">
 <#list entity.checkPoints?sort_by("checkpointId") as checkPoint>
 <#assign checkPointContent+=checkPoint.shortName+" = "+checkPoint.checkpointId?c+"U">
<#if entity.checkPoints?size-1!=checkPoint_index>
<#assign checkPointContent+=",\n    ">
</#if>
 </#list>
<#assign checkPointContent+="\n">
<#assign checkPointContent+="};">
<#assign checkPointContent+="\n">
</#if>
<#return checkPointContent>
</#function>