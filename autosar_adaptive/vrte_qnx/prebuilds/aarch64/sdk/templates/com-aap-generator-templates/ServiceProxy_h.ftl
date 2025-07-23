<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file  ${name?lower_case}_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */ 
<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_PROXY_INCLUDED
#define ${namespaces}${name?upper_case}_PROXY_INCLUDED


#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_common.h"
#include "service_deployment/Proxy.hpp"

<#if events?has_content >
#include "ara/com/ProxyEvent.hpp"
</#if>
<#if fields?has_content >
#include "ara/com/ProxyField.hpp"
</#if>
<#if methods?has_content>
#include "ara/com/ProxyMethod.hpp"
</#if>

<#-- This line is for status viewing purpose, till DDS is fully implemented -->
// DDS VRTE-FS option (-dds) option is ${cliargs["dds_generation"]?string}

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list> 
namespace proxy
{ 

<#if events?has_content >
namespace events
{
<#list events as event>
using ${event.shortName?cap_first} = ara::com::ProxyEvent<<@fulltype event.type/>>;

</#list> 
} // namespace events
</#if>

<#if methods?has_content >
namespace methods
{
<#list methods as method>
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
    <#assign inArgs = getMethodArgs(method, "IN") />
    <#assign ff = isFireAndForgetMethod(method) />
    <#assign argTypes = getArgTypes(inArgs) />
    <#if ff>
using ${method.shortName?cap_first} = ara::com::ProxyMethodFireForget<${argTypes?join(", ")}>;
    <#else>
using ${method.shortName?cap_first} = ara::com::ProxyMethod<Output${method.shortName}<#if argTypes?has_content>, ${argTypes?join(", ")}</#if>>;
    </#if>
</#list>
} // namespace methods
</#if>

<#if fields?has_content >
namespace fields
{
  <#list fields as field>
// using ${field.shortName?cap_first} = ara::com::ProxyField<<@fulltype field.type/>, ${field.hasGetter?c}, ${field.hasSetter?c}, ${field.hasNotifier?c}>;
using ${field.shortName?cap_first} = ara::com::ProxyField<<@fulltype field.type/>>;
  </#list> 
} // namespace fields
</#if>


class ${name?cap_first}Proxy : private ::com::service_deployment::Proxy
{
    using BaseClass = ::com::service_deployment::Proxy;

public: 
    /**
     * @brief The Proxy's HandleType.
     */
    using HandleType = ::com::ServiceHandle;
    
    /**
     * @brief Construct the proxy with a handle.
     *
     * @param handle The identification of the service the proxy should represent,
     * obtained via (Start-)FindService.
     * 
     * @remark
     * @ID{[SWS_CM_00131]}
     */
    <#--- Implicit tested in Proxy_app3_CT.cpp IPC_MaxSlotsPerSubscriber --->
    explicit ${name?cap_first}Proxy(const HandleType& handle);

    /**
     * @brief Destructor.
     */
    ~${name?cap_first}Proxy() override;

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a list of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00122]}
     */
    <#--- Tested in Proxy_app1_CT.cpp IPC_TestFindServiceWithInstanceIdentifier, Implicit_TestFindServiceWithInstanceIdentifier --->
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier instance);

    /**
     * @brief Find the available services.
     *
     * FindService is a "one-shot" synchronous find request, which reports the available services at the time of the request.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a list of of matching service instances, in case the find request executed succesfully.
     * In case errors occurs during find request, a result containing an error code will be returned.
     *
     * @ID{[SWS_CM_00622]}
     */
    <#--- Tested in Proxy_app1_CT.cpp SOMEIP_TestFindServiceWithInstanceSpecifier, IPC_TestFindServiceWithInstanceSpecifier --->
    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::core::InstanceSpecifier instance);

    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param instance Which instance of the service to be requested, wildcards may be given (i.e. ara::com::InstanceIdentifier::Any).
     * Default value is wildcard.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00123]}
     */
    <#--- Tested in Proxy_app1_CT.cpp IPC_TestFindServiceWithInstanceSpecifier --->
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
        ara::com::InstanceIdentifier instance);
       
    /**
     * @brief Start to find the available services.
     *
     * StartFindService allows the registration of a handler, which gets called anytime the service availability changes.
     *
     * @param handler This handler gets called any time the service availability of the services matching the given
     * instance criteria changes. The middleware will continuously monitor
     * the availability of the services and call the handler on any change.
     *
     * @param specifier Which instance(s) of the service to be requested.
     *
     * @return A Result struct encapsulating a handle for this request, which shall be used to stop the availability monitoring 
     * and related firing of the given handler (see StopFindService()).
     * In case errors occur during request, a Result containing an error code will be returned.
     * 
     * @ID{[SWS_CM_00623]}
     */
    <#--- Tested in Proxy_app1_CT.cpp SOMEIP_TestStartFindServiceWithInstanceSpecifierAndStop, IPC_TestStartFindServiceWithInstanceSpecifierAndStop --->
    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
        ara::core::InstanceSpecifier instance);
    
    /**
     * @brief Method to stop finding service request.
     *
     * @ID{[SWS_CM_00125]}
     */
    <#--- Tested in Proxy_app1_CT.cpp SOMEIP_TestStartFindServiceWithInstanceSpecifierAndStop, IPC_TestStartFindServiceWithInstanceSpecifierAndStop --->
    using BaseClass::StopFindService;
       
<#if events?has_content>
    /* Events */
  <#list events as event>
    events::${event.shortName?cap_first} ${event.shortName}{};  
  </#list> 
</#if>  
<#if methods?has_content>
    /* Methods */ 
  <#list methods as method>
    methods::${method.shortName?cap_first} ${method.shortName}{};  
  </#list> 
</#if>
<#if fields?has_content>     
    /* Fields */ 
  <#list fields as field>
    fields::${field.shortName?cap_first} ${field.shortName}{}; 
  </#list> 
</#if>

};

} // namespace proxy
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 


#endif
