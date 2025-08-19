<#include "HelperMacros.ftl" ignore_missing=true>
<#function getDataIdModeEnum value>
    <#switch value>
        <#case "ALL-16-BIT">
        <#return "::com::e2e::DataIdMode::ALL_16_BIT">
        <#case "ALTERNATING-8-BIT">
        <#return "::com::e2e::DataIdMode::ALTERNATING_8_BIT">
        <#case "LOWER-8-BIT">
        <#return "::com::e2e::DataIdMode::LOWER_8_BIT">
        <#case "LOWER-12-BIT">
        <#return "::com::e2e::DataIdMode::LOWER_12_BIT">
        <#default>
        <#return "::com::e2e::DataIdMode::INVALID">
    </#switch>
</#function>
${licenseHeader}
/**
 * \\file  ${name?lower_case}_e2econfig.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */
<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_E2ECONFIG_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_E2ECONFIG_HPP_INCLUDED

#include "e2e/E2EFactory.hpp"
#include "e2e/E2EProfiles.hpp"
#include "ara/com/types.h"
#include "ara/core/string.h"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 

class ${name?cap_first}E2EConfig
{
public:

    static ::com::e2e::IE2EChecker* getChecker(uint16_t instanceId, const ara::core::String& eventName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(eventName);
        <#if (someipInstances)?has_content>
        <#list someipInstances as instance>
        <#if instance.requiredServiceInstanceId?has_content>
        <#if instance.e2eEventProtectionProps?has_content>
        <#list instance.e2eEventProtectionProps as e2eEventConfigElement>
        <#assign e2eProfileConfiguration = e2eEventConfigElement.e2eProfileConfiguration>
        <#assign instanceId = getRequiredServiceInstanceId(instance)>
        <#if e2eEventConfigElement.event.event?has_content>
        <#assign elementName = "${e2eEventConfigElement.event.shortName}">
        <#else>
        <#-- use the shortName of the Field -->
        <#assign elementName = "${util.getParent(e2eEventConfigElement.event).shortName}">
        </#if>
        if((${instanceId}U == instanceId) &&
           (eventName == "${elementName}"))
        {
            ::com::e2e::StateMachineConfig sm { ${e2eProfileConfiguration.windowSizeValid}, // windowSizeValid
            ${e2eProfileConfiguration.windowSizeInvalid}, // windowSizeInvalid
            ${e2eProfileConfiguration.windowSizeInit}, // windowSizeInit
            ${e2eProfileConfiguration.clearFromValidToInvalid?c}, // clearFromValidToInvalid
            ${e2eProfileConfiguration.maxErrorStateInit}, // maxErrorStateInit
            ${e2eProfileConfiguration.maxErrorStateInvalid}, // maxErrorStateInvalid
            ${e2eProfileConfiguration.maxErrorStateValid}, // maxErrorStateValid
            ${e2eProfileConfiguration.minOkStateInit}, // minOkStateInit
            ${e2eProfileConfiguration.minOkStateInvalid}, // minOkStateInvalid
            ${e2eProfileConfiguration.minOkStateValid} // minOkStateValid
            };
            <#if e2eProfileConfiguration.profileName == "PROFILE_04">
            ::com::e2e::ProfileConfig_04 profile_04 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EChecker(profile_04);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_05">
            ::com::e2e::ProfileConfig_05 profile_05 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.dataLength}, // dataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0,
            sm };
            return ::com::e2e::getE2EChecker(profile_05);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_06">
            ::com::e2e::ProfileConfig_06 profile_06 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EChecker(profile_06);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_07">
            ::com::e2e::ProfileConfig_07 profile_07 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EChecker(profile_07);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_11">
            ::com::e2e::ProfileConfig_11 profile_11 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${getDataIdModeEnum(e2eProfileConfiguration.dataIdMode)}, // dataIdMode
            ${e2eEventConfigElement.dataLength}, // dataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EChecker(profile_11);
            <#else>
            <#stop "The E2EProfileName ${e2eProfileConfiguration.profileName} used in ${e2eEventConfigElement.event.shortName} is not supported. Please check configuration files!">
            </#if>
        }
        
        </#list>
        </#if>
        </#if>
        </#list>
        </#if>
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EChecker(::com::e2e::ProfileConfig_Disabled());
    }
    
    static ::com::e2e::IE2EProtector* getProtector(uint16_t instanceId, const ara::core::String& eventName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(eventName);
        <#if (someipInstances)?has_content>
        <#list someipInstances as instance>
        <#if instance.serviceInstanceId?has_content>
        <#if instance.e2eEventProtectionProps?has_content>
        <#list instance.e2eEventProtectionProps as e2eEventConfigElement>
        <#assign e2eProfileConfiguration = e2eEventConfigElement.e2eProfileConfiguration>
        <#assign instanceId = instance.serviceInstanceId>
        <#if e2eEventConfigElement.event.event?has_content>
        <#assign elementName = "${e2eEventConfigElement.event.shortName}">
        <#else>
        <#-- use the shortName of the Field -->
        <#assign elementName = "${util.getParent(e2eEventConfigElement.event).shortName}">
        </#if>
        if((${instanceId}U == instanceId) &&
           (eventName == "${elementName}"))
        {
            ::com::e2e::StateMachineConfig sm;

            <#if e2eProfileConfiguration.profileName == "PROFILE_04">
            ::com::e2e::ProfileConfig_04 profile_04 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EProtector(profile_04);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_05">
            ::com::e2e::ProfileConfig_05 profile_05 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.dataLength}, // dataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0,
            sm };
            return ::com::e2e::getE2EProtector(profile_05);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_06">
            ::com::e2e::ProfileConfig_06 profile_06 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EProtector(profile_06);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_07">
            ::com::e2e::ProfileConfig_07 profile_07 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${e2eEventConfigElement.minDataLength}, // minDataLength
            ${e2eEventConfigElement.maxDataLength}U, // maxDataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EProtector(profile_07);
            <#elseif e2eProfileConfiguration.profileName == "PROFILE_11">
            ::com::e2e::ProfileConfig_11 profile_11 { <#list e2eEventConfigElement.dataIds as dataId >${dataId},</#list> // dataId
            ${getDataIdModeEnum(e2eProfileConfiguration.dataIdMode)}, // dataIdMode
            ${e2eEventConfigElement.dataLength}, // dataLength
            ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
            0, // offset
            sm };
            return ::com::e2e::getE2EProtector(profile_11);
            <#else>
            <#stop "The E2EProfileName ${e2eProfileConfiguration.profileName} used in ${e2eEventConfigElement.event.shortName} is not supported. Please check configuration files!">
            </#if>
        }
        
        </#list>
        </#if>
        </#if>
        </#list>
        </#if>
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EProtector(::com::e2e::ProfileConfig_Disabled());
    }

    static ::com::e2e::IE2EChecker* getMethodChecker(uint16_t instanceId, const ara::core::String& methodName, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(methodName);
        static_cast<void>(processName);
        <#if instanceToPortMappings??>
        <#list instanceToPortMappings as entry>
        <#assign serviceInstance = entry.getServiceInstance() />
        <#assign serviceInstanceId = 0 />
        <#assign serviceInstanceIdPresent = true />
        <#if (serviceInstance.getServiceInstanceId())?has_content>
        <#assign serviceInstanceId = serviceInstance.getServiceInstanceId() />
        <#elseif (serviceInstance.getRequiredServiceInstanceId())?has_content>
        <#assign serviceInstanceId = getRequiredServiceInstanceId(serviceInstance) />
        <#else>
        <#assign serviceInstanceIdPresent = false />
        </#if>
        <#if serviceInstanceIdPresent == true>
        <#if (serviceInstance.getE2eMethodProtectionProps())?has_content>
        <#if (entry.getProcess())?has_content>
        if((processName == "${entry.getProcess().getShortName()}") &&
           (${serviceInstanceId}U == instanceId))
        {
            <#list serviceInstance.getE2eMethodProtectionProps() as e2eMethodConfigElement>
            <#assign e2eProfileConfiguration = e2eMethodConfigElement.e2eProfileConfiguration>
            if(methodName == "${e2eMethodConfigElement.method.shortName}")
            {
                ::com::e2e::StateMachineConfig sm {
                    ${e2eProfileConfiguration.windowSizeValid}, // windowSizeValid
                    ${e2eProfileConfiguration.windowSizeInvalid}, // windowSizeInvalid
                    ${e2eProfileConfiguration.windowSizeInit}, // windowSizeInit
                    ${e2eProfileConfiguration.clearFromValidToInvalid?c}, // clearFromValidToInvalid
                    ${e2eProfileConfiguration.maxErrorStateInit}, // maxErrorStateInit
                    ${e2eProfileConfiguration.maxErrorStateInvalid}, // maxErrorStateInvalid
                    ${e2eProfileConfiguration.maxErrorStateValid}, // maxErrorStateValid
                    ${e2eProfileConfiguration.minOkStateInit}, // minOkStateInit
                    ${e2eProfileConfiguration.minOkStateInvalid}, // minOkStateInvalid
                    ${e2eProfileConfiguration.minOkStateValid} // minOkStateValid
                };
                <#if e2eProfileConfiguration.profileName == "PROFILE_04m">
                ::com::e2e::ProfileConfig_04m profile_04m { 
                    <#list e2eMethodConfigElement.dataIds as dataId >${dataId},</#list> // dataId
                    ${e2eMethodConfigElement.minDataLength}, // minDataLength
                    ${e2eMethodConfigElement.maxDataLength}U, // maxDataLength
                    ${e2eMethodConfigElement.sourceId}, // sourceId
                    ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
                    0, // offset
                    sm
                };
                return ::com::e2e::getE2EChecker(profile_04m);
                <#else>
                <#stop "The E2EProfileName ${e2eProfileConfiguration.profileName} used in ${e2eMethodConfigElement.method.shortName} is not supported. Please check configuration files!">
                </#if>
            }
            </#list>
        }
        <#else>
        <#stop "Missing process for ${entry.shortName}. Please check configuration files!">
        </#if>
        </#if>
        </#if>
        </#list>
        </#if>
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EChecker(::com::e2e::ProfileConfig_Disabled());
    }

    static ::com::e2e::IE2EProtector* getMethodProtector(uint16_t instanceId, const ara::core::String& methodName, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(methodName);
        static_cast<void>(processName);
        <#if instanceToPortMappings??>
        <#list instanceToPortMappings as entry>
        <#assign serviceInstance = entry.getServiceInstance() />
        <#assign serviceInstanceId = 0 />
        <#assign serviceInstanceIdPresent = true />
        <#if (serviceInstance.getServiceInstanceId())?has_content>
        <#assign serviceInstanceId = serviceInstance.getServiceInstanceId() />
        <#elseif (serviceInstance.getRequiredServiceInstanceId())?has_content>
        <#assign serviceInstanceId = getRequiredServiceInstanceId(serviceInstance) />
        <#else>
        <#assign serviceInstanceIdPresent = false />
        </#if>
        <#if serviceInstanceIdPresent == true>
        <#if (serviceInstance.getE2eMethodProtectionProps())?has_content>
        <#if (entry.getProcess())?has_content>
        if((processName == "${entry.getProcess().getShortName()}") &&
           (${serviceInstanceId}U == instanceId))
        {
            <#list serviceInstance.getE2eMethodProtectionProps() as e2eMethodConfigElement>
            <#assign e2eProfileConfiguration = e2eMethodConfigElement.e2eProfileConfiguration>
            if(methodName == "${e2eMethodConfigElement.method.shortName}")
            {
                ::com::e2e::StateMachineConfig sm;

                <#if e2eProfileConfiguration.profileName == "PROFILE_04m">
                ::com::e2e::ProfileConfig_04m profile_04m { 
                    <#list e2eMethodConfigElement.dataIds as dataId >${dataId},</#list> // dataId
                    ${e2eMethodConfigElement.minDataLength}, // minDataLength
                    ${e2eMethodConfigElement.maxDataLength}U, // maxDataLength
                    ${e2eMethodConfigElement.sourceId}, // sourceId
                    ${e2eProfileConfiguration.maxDeltaCounter}, // maxDeltaCounter
                    0, // offset
                    sm
                };
                return ::com::e2e::getE2EProtector(profile_04m);
                <#else>
                <#stop "The E2EProfileName ${e2eProfileConfiguration.profileName} used in ${e2eMethodConfigElement.method.shortName} is not supported. Please check configuration files!">
                </#if>
            }
            </#list>
        }
        <#else>
        <#stop "Missing process for ${entry.shortName}. Please check configuration files!">
        </#if>
        </#if>
        </#if>
        </#list>
        </#if>
        
        // If this point is reached, either there was no configuration or something went wrong
        return ::com::e2e::getE2EProtector(::com::e2e::ProfileConfig_Disabled());
    }

    static bool hasE2EMethods(uint16_t instanceId, const ara::core::String& processName)
    {
        static_cast<void>(instanceId);
        static_cast<void>(processName);
        <#if instanceToPortMappings??>
        <#list instanceToPortMappings as entry>
        <#assign serviceInstance = entry.getServiceInstance() />
        <#assign serviceInstanceId = 0 />
        <#assign serviceInstanceIdPresent = true />
        <#if (serviceInstance.getServiceInstanceId())?has_content>
        <#assign serviceInstanceId = serviceInstance.getServiceInstanceId() />
        <#elseif (serviceInstance.getRequiredServiceInstanceId())?has_content>
        <#assign serviceInstanceId = getRequiredServiceInstanceId(serviceInstance) />
        <#else>
        <#assign serviceInstanceIdPresent = false />
        </#if>
        <#if serviceInstanceIdPresent == true>
        <#if (serviceInstance.getE2eMethodProtectionProps())?has_content>
        <#if (entry.getProcess())?has_content>
        if((processName == "${entry.getProcess().getShortName()}") &&
           (${serviceInstanceId}U == instanceId))
        {
            return true;
        }
        </#if>
        </#if>
        </#if>
        </#list>
        </#if>
        return false;
    }
};

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 

#endif
