<#include "HelperMacros.ftl" ignore_missing=true>
<#-- Current limitation - Instance Check-->
<#if serviceId != "0x0">
    <#assign providedInstanceIds = [] />
    <#assign requiredInstanceIds = [] />
    <#if (someipInstances)?has_content>
        <#list someipInstances as instance>
            <#if (instance.serviceInstanceId)?has_content>
                <#if !(providedInstanceIds?seq_contains("${instance.serviceInstanceId}"))>
                    <#assign providedInstanceIds = providedInstanceIds + [ "${instance.serviceInstanceId}" ] />
                </#if>
            </#if>
            <#if (instance.requiredServiceInstanceId)?has_content>
                <#assign requiredInstanceId = getRequiredServiceInstanceId(instance) />
                <#if !(requiredInstanceIds?seq_contains("${requiredInstanceId}"))>
                    <#assign requiredInstanceIds = requiredInstanceIds + [ "${requiredInstanceId}" ] />
                </#if>
            </#if>
        </#list>
    </#if>
    <#if !providedInstanceIds?has_content && !requiredInstanceIds?has_content>
    <@error> No required instance configured, if no provided instance is configured default value 0 is used</@>
    </#if>
</#if>
<#function getProtocolAsEnum sipevent>
    <#if (sipevent.transportProtocol)?has_content && sipevent.transportProtocol == "TCP">
        <#return "ara::com::TransportLayerProtocolEnum::TCP">
    </#if>
    <#return "ara::com::TransportLayerProtocolEnum::UDP">
</#function>
<#function getSessionHandling>
    <#if (someipTransformationProps.sessionHandling)?has_content && someipTransformationProps.sessionHandling == "SESSION-HANDLING-ACTIVE">
        <#return "true">
    </#if>
    <#return "false">
</#function>
<#function getSegmentlength sipevent>
    <#if (sipevent.maximumSegmentLength)?has_content && sipevent.maximumSegmentLength != 0>
        <#return sipevent.maximumSegmentLength >
    </#if>
    <#return 1404>
</#function>
${licenseHeader}

<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_MAPPING_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/Service.hpp"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list>

/******************************
 * 
 * Generated file containing the service Configuration
 *
 * Service Interface: ${name}
 * 
 * *****************************/


<#if events?has_content>
  <#assign eventConfigsVarName = "${name}_EventConfigs"/>
 /***************
 * Events
 * **************/

  <#if serviceId == "0x0">
/** \brief Ipc event configuration */
static ::com::config::ipc::Event ${eventConfigsVarName}[]
{
    <#list events as event>
    {"${event.shortName}", ${event_index}, true /* ${usesHeapAllocation(event.type)} */, ${getMaxSize(event)} }<#if events?size-1!=event_index>,</#if>
    </#list>
  <#else>
/** \brief SomeIp event configuration */
static ::com::config::someip::Event ${eventConfigsVarName}[]
{
    <#list sipevents as sipevent>
    {"${sipevent.event.shortName}", ${sipevent.eventId}U, ${getMaxSize(sipevent.event)}U, ${getSessionHandling()}, ${getProtocolAsEnum(sipevent)}, ${getSegmentlength(sipevent)}U}<#if sipevents?size-1!=sipevent_index>,</#if>
    </#list>    
  </#if>
};
<#else>
  <#assign eventConfigsVarName = "nullptr"/>
</#if>


<#if methods?has_content>
  <#assign methodConfigsVarName = "${name}_MethodConfigs"/>
 /***************
 * Methods
 * **************/

  <#if serviceId == "0x0">
/** \brief Ipc method configuration */
static ::com::config::ipc::Method ${methodConfigsVarName}[]
{
    <#list methods as method>
    {"${method.shortName}", ${method_index}, true, ${getMaxSize(method)}, ${getMaxSize(method)}}<#if methods?size-1!=method_index>,</#if>
    </#list>
  <#else>
/** \brief SomeIp method configuration */
static ::com::config::someip::Method ${methodConfigsVarName}[]
{
    <#list sipmethods as sipmethod>
    {"${sipmethod.method.shortName}", ${sipmethod.methodId}U, ${getMaxSize(sipmethod.method)}U, ${getMaxSize(sipmethod.method)}U}<#if sipmethods?size-1!=sipmethod_index>,</#if>
    </#list>
  </#if>
};
<#else>
  <#assign methodConfigsVarName = "nullptr"/>
</#if>


<#if fields?has_content>
  <#assign fieldConfigsVarName = "${name}_FieldConfigs"/>
 /***************
 * Fields
 * **************/

  <#if serviceId == "0x0">
/** \brief Ipc field configuration */
static ::com::config::ipc::Field ${fieldConfigsVarName}[]
{
    <#list fields as field>
    {
        "${field.shortName}",
        ${field.hasGetter?c},
        ${field.hasSetter?c},
        ${field.hasNotifier?c},
        {<#if field.hasGetter==true>"${field.shortName}_getter", ${field_index*2 + 16384}, true, ${getMaxSize(field)}, ${getMaxSize(field)}<#else>nullptr, 0, 0, 0, 0</#if>},
        {<#if field.hasSetter==true>"${field.shortName}_setter", ${field_index*2 + 16385}, true, ${getMaxSize(field)}, ${getMaxSize(field)}<#else>nullptr, 0, 0, 0, 0</#if>},
        {<#if field.hasNotifier==true>"${field.shortName}", ${field_index*2 + 16384}, true /* ${usesHeapAllocation(field.type)} */, ${getMaxSize(field)} <#else>nullptr, 0, false, 0</#if>}
    }<#if fields?size-1!=field_index>,</#if>
   </#list>
  <#else>
/** \brief SomeIp field configuration */
static ::com::config::someip::Field ${fieldConfigsVarName}[]
{
    <#list sipfields as sipfield>
    {
        "${sipfield.field.shortName}",
        ${sipfield.field.hasGetter?c},
        ${sipfield.field.hasSetter?c},
        ${sipfield.field.hasNotifier?c},
        {<#if sipfield.field.hasGetter==true>"${sipfield.field.shortName}_getter"<#else>nullptr</#if>,<#if sipfield.get?has_content>${sipfield.get.methodId},${getMaxSize(sipfield.field)},${getMaxSize(sipfield.field)}<#else>0, 0, 0</#if>},
        {<#if sipfield.field.hasSetter==true>"${sipfield.field.shortName}_setter"<#else>nullptr</#if>,<#if sipfield.set?has_content>${sipfield.set.methodId},${getMaxSize(sipfield.field)},${getMaxSize(sipfield.field)}<#else>0, 0, 0</#if>},
        {<#if sipfield.field.hasNotifier==true>"${sipfield.field.shortName}",${sipfield.notifier.eventId}, ${getMaxSize(sipfield.field)}, ${getSessionHandling()}, ${getProtocolAsEnum(sipfield.notifier)}, ${getSegmentlength(sipfield.notifier)}<#else>nullptr,0,0,false, ara::com::TransportLayerProtocolEnum::UDP, 1404</#if>}
    }<#if sipfields?size-1!=sipfield_index>,</#if>
   </#list>
  </#if>
}; 
<#else>
  <#assign fieldConfigsVarName = "nullptr"/>
</#if>

/******************************
 *
 * Service Configuration: ${name}
 * 
 * *****************************/
 /** \brief Configuration Container */
<#if serviceId == "0x0">
static struct ::com::config::ipc::ServiceInterface ${name}_ServiceIntfCfg
{
    ${name?cap_first}::GetServiceIdentifier(),
    ${eventConfigsVarName},
    ${methodConfigsVarName},
    ${fieldConfigsVarName}
<#else>
static ::com::config::someip::ServiceInterface ${name}_ServiceIntfCfg
{
    ${serviceId}U,
    ${serviceVersion?split(".")[0]}U,
    ${serviceVersion?split(".")[1]}U,
    ${eventConfigsVarName},
    ${methodConfigsVarName},
    ${fieldConfigsVarName}
</#if>
};
<#if serviceId == "0x0">
    <#assign providedIpcServiceInstancesVarName = "${name}_ProvidedIpcServiceInstances"/>
    <#assign requiredIpcServiceInstancesVarName = "${name}_RequiredIpcServiceInstances"/>
    <#assign providedSomeIpServiceInstancesVarName = "nullptr"/>
    <#assign requiredSomeIpServiceInstancesVarName = "nullptr"/>

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::ProvidedServiceInstance ${name}_ProvidedIpcServiceInstances[]
{
    {
        &${name}_ServiceIntfCfg
    }
};

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR IPC
 *
 * ***************************************************************/

static ::com::config::ipc::RequiredServiceInstance ${name}_RequiredIpcServiceInstances[]
{
    {
        &${name}_ServiceIntfCfg
    }
};
<#else>
    <#assign providedIpcServiceInstancesVarName = "nullptr"/>
    <#assign requiredIpcServiceInstancesVarName = "nullptr"/>
    <#if (providedInstanceIds)?has_content>
        <#assign providedSomeIpServiceInstancesVarName = "${name}_ProvidedSomeIpServiceInstances"/>

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL PROVIDED SERVICE INSTANCES FOR SOMEIP
 *
 * ***************************************************************/

static ::com::config::someip::ProvidedServiceInstance ${name}_ProvidedSomeIpServiceInstances[]
{
        <#list providedInstanceIds as instanceId>
    {
        &${name}_ServiceIntfCfg,
        ${instanceId}U
    }<#if providedInstanceIds?size-1!=instanceId_index>,</#if>
        </#list>
};
    <#else>
        <#assign providedSomeIpServiceInstancesVarName = "nullptr"/>
    </#if>

    <#if (requiredInstanceIds)?has_content>
        <#assign requiredSomeIpServiceInstancesVarName = "${name}_RequiredSomeIpServiceInstances"/>

/*****************************************************************
 *
 * CONFIG CONTAINER WITH ALL REQUIRED SERVICE INSTANCES FOR SOMEIP
 *
 * ***************************************************************/

static ::com::config::someip::RequiredServiceInstance ${name}_RequiredSomeIpServiceInstances[]
{
        <#assign instanceIds = [] />
        <#list someipInstances as instance>
            <#if (instance.requiredServiceInstanceId)?has_content>
                <#assign requiredInstanceId = getRequiredServiceInstanceId(instance) />
                <#if !(instanceIds?seq_contains("${requiredInstanceId}"))>
                    <#assign instanceIds = instanceIds + [ "${requiredInstanceId}" ] />
    {
                    <#if instance.requiredMinorVersion?has_content>
                        <#if instance.requiredMinorVersion == "ANY">
                            <#assign requiredMinorVersion = 4294967295>
                        <#else>
                            <#assign requiredMinorVersion = instance.requiredMinorVersion>
                        </#if>
                    <#else>
                        <#assign requiredMinorVersion = 4294967295>
                    </#if>
                    <#if instance.versionDrivenFindBehavior?has_content>
                        <#assign findBehavior = instance.versionDrivenFindBehavior>
                    <#else>
                        <#assign findBehavior = "EXACT-OR-ANY-MINOR-VERSION">
                    </#if>
                    <#if findBehavior == "EXACT-OR-ANY-MINOR-VERSION">
                        <#assign minimumMinorVersionFlag = "false">
                    <#else>
                        <#assign minimumMinorVersionFlag = "true">
                    </#if>
        &${name}_ServiceIntfCfg,
        ${requiredInstanceId}U,
        ${requiredMinorVersion}U,
        ${minimumMinorVersionFlag},
        {
                    <#if instance.blacklistedVersions?has_content>
                        <#list instance.blacklistedVersions as version>
                            <#if version.minorVersion?has_content>
             ${version.minorVersion}U<#if instance.blacklistedVersions?size-1!=version_index>,</#if>
                            </#if>
                        </#list>
                    </#if>
        }
    }<#if requiredInstanceIds?size!=instanceIds?size>,</#if>
                </#if>
            </#if>
        </#list>
};
    <#else>
        <#assign requiredSomeIpServiceInstancesVarName = "nullptr"/>
    </#if>
</#if>

/******************************
 * 
 * TOP-LEVEL CONFIG 
 * 
 * *****************************/

static ::com::config::Service ${name}Cfg
{
    "${name}",
    ${providedIpcServiceInstancesVarName},
    ${requiredIpcServiceInstancesVarName},
    ${providedSomeIpServiceInstancesVarName},
    ${requiredSomeIpServiceInstancesVarName}
};

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 

#endif
