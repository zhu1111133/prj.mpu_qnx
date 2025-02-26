<#include "HelperMacros.ftl" ignore_missing=true>
<#macro generateInstanceSpecifier component nestCompName port executableName instanceId nestCnt>
    <#if (nestCnt > 1024)>
        <#stop "Composition nest count is bigger than 1024. Please change configuration files!">
    </#if>
    <#if (component.getComponents())?has_content>
        <#list component.getComponents() as comp>
            <#assign compName = component.getShortName() />
            <#assign compProtoName = comp.getShortName() />
            <#assign str = "${nestCompName}/${compName}/${compProtoName}" >
            <#assign type = comp.getType() />
            <#assign cnt = nestCnt + 1 />
            <@generateInstanceSpecifier type str port executableName instanceId cnt />
        </#list>
    <#else>
        <#list component.getPorts() as port2>
            <#if port == port2>
                <#assign compName = component.getShortName() />
                <#assign portName = port.getShortName() />
                <#assign specifier = "${nestCompName}/${compName}/${portName}" />

        // App ${executableName}, InstanceId ${instanceId}
        {
            ara::com::InstanceIdentifier instanceIdentifier("${instanceId}");
            ::com::SetDeploymentType(instanceIdentifier, ara::com::NetworkBindingEnum::SOME_IP);
            ::com::config::InstanceSpecCfg::get().addSpecifierEntry(
                    ara::core::InstanceSpecifier("${specifier}"),
                    instanceIdentifier);
        }

            </#if>
        </#list>
    </#if>
</#macro>

#include "config/InstanceSpecCfg.hpp"
#include "${name?lower_case}_factory.h"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 

${name?cap_first}InstanceSpecMapping::${name?cap_first}InstanceSpecMapping()
{
    <#if instanceToPortMappings??>
        <#list instanceToPortMappings as entry>

            <#assign instanceId = 0 />
            <#assign serviceIdPresent = true />

            <#if (entry.getServiceInstance().getRequiredServiceInstanceId())?has_content>
                <#assign instanceId = getRequiredServiceInstanceId(entry.getServiceInstance()) />
            <#elseif (entry.getServiceInstance().getServiceInstanceId())?has_content>
                <#assign instanceId = entry.getServiceInstance().getServiceInstanceId() />
            <#else>
                <#stop "Missing service instance id for ${entry.shortName}. Please check configuration files!">
                <#assign serviceIdPresent = false />
            </#if>

            <#assign port = entry.getPortPrototype().getTargetPortPrototype() />

            <#assign executable = entry.getProcess().getExecutable() />
            <#assign executableName = executable.getShortName() />

            <#assign rootSw = executable.getRootSwComponentPrototype() />
            <#assign rootSwName = rootSw.getShortName() />

            <#assign component = rootSw.getApplicationType() />
            <#assign execRootName = "${executableName}/${rootSwName}" />

            <#if serviceIdPresent == true>
                <#assign cnt = 0 />
                <@generateInstanceSpecifier component execRootName port executableName instanceId cnt />
            </#if>
        </#list>
    </#if>
}

void ${name?cap_first}InstanceSpecMapping::Init()
{
    static ${name?cap_first}InstanceSpecMapping ${name}SpecMapping;
}

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>
