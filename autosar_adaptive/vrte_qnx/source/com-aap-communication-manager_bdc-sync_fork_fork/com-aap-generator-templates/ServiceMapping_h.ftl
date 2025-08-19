<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}

<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_MAPPING_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "config/implicit/Service.hpp"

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


/** \brief Method to get service configuration for service proxy and skeleton */
<#--- Tested in MappingFtl_CT.cpp CustomSizeOfMembers, ImplicitServiceElements, CheckOrderingOfServiceInterfaceComponents --->
static ::com::config::implicit::Deployment& Get${name?cap_first}ServiceIntfCfg()
{
<#if events?has_content>
  <#assign eventConfigsVarName = "${name}_EventConfigs"/>
    /***************
    * Events
    * **************/

    <#--- Tested in MappingFtl_CT.cpp: CustomSizeOfMembers & CheckOrderingOfServiceInterfaceComponents --->
    /** \brief Implicit event configuration */
    static ::com::config::implicit::Event ${eventConfigsVarName}[]
    {
    <#list events?sort_by("shortName") as event>
        {"${event.shortName}", ${event_index}U, ${getAdminDataValue(event, "size", 10240)}U, ${getAdminDataValue(event, "maxslotsperpublisher", 20)}UL, ${getAdminDataValue(event, "maxslotspersubscriber", 10)}UL }<#if events?size-1!=event_index>,</#if>
    </#list>
    };
<#else>
  <#assign eventConfigsVarName = "nullptr"/>
</#if>


<#if methods?has_content>
  <#assign methodConfigsVarName = "${name}_MethodConfigs"/>
    /***************
    * Methods
    * **************/

    <#--- Tested in MappingFtl_CT.cpp: CustomSizeOfMembers & CheckOrderingOfServiceInterfaceComponents --->
    /** \brief Implicit method configuration */
    static ::com::config::implicit::Method ${methodConfigsVarName}[]
    {
        <#list methods?sort_by("shortName") as method>
        <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
        <#assign requestSerializationSize = getRequestSerializationSize(method) />
        <#assign responseSerializationSize = getResponseSerializationSize(method) />	  
        {"${method.shortName}", ${method_index}U, ${requestSerializationSize}U, ${responseSerializationSize}U, ${getAdminDataValue(method, "maxslots", 20)}U}<#if methods?size-1!=method_index>,</#if>
        </#list>
    };
<#else>
  <#assign methodConfigsVarName = "nullptr"/>
</#if>


    <#if fields?has_content>
      <#assign fieldConfigsVarName = "${name}_FieldConfigs"/>
    /***************
    * Fields
    * **************/

    <#--- Tested in MappingFtl_CT.cpp: CustomSizeOfMembers & CheckOrderingOfServiceInterfaceComponents --->
    /** \brief Implicit field configuration */
    static ::com::config::implicit::Field ${fieldConfigsVarName}[]
    {
        <#list fields?sort_by("shortName") as field>
        {
            "${field.shortName}",
            ${field.hasGetter?c},
            ${field.hasSetter?c},
            ${field.hasNotifier?c},
            {<#if field.hasGetter==true>"${field.shortName}_getter", ${field_index*2 + 16384}U, ${getAdminDataValue(field, "size", 10240)}U, ${getAdminDataValue(field, "size", 10240)}U, ${getAdminDataValue(field, "maxslots", 20)}U<#else>nullptr, 0U, 0U, 0U, 0U</#if>},
            {<#if field.hasSetter==true>"${field.shortName}_setter", ${field_index*2 + 16385}U, ${getAdminDataValue(field, "size", 10240)}U, ${getAdminDataValue(field, "size", 10240)}U, ${getAdminDataValue(field, "maxslots", 20)}U<#else>nullptr, 0U, 0U, 0U, 0U</#if>},
            {<#if field.hasNotifier==true>"${field.shortName}", ${field_index*2 + 16384}U, ${getAdminDataValue(field, "size", 10240)}U, ${getAdminDataValue(field, "maxslotsperpublisher", 20)}UL, ${getAdminDataValue(field, "maxslotspersubscriber", 10)}UL<#else>nullptr, 0U, 0U, 0UL, 0UL</#if>}
        }<#if fields?size-1!=field_index>,</#if>
      </#list>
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
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    // clang-format on
    <#--- Tested in MappingFtl_CT.cpp: ImplicitServiceElements --->
    static struct ::com::config::implicit::Deployment ${name}_ServiceIntfCfg
    {
        "${fullInterfaceName}",
        ${name?cap_first}::GetServiceIdentifier(),
        ${eventConfigsVarName},
        ${methodConfigsVarName},
        ${fieldConfigsVarName}
    };
    return ${name}_ServiceIntfCfg;
}

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 

#endif
