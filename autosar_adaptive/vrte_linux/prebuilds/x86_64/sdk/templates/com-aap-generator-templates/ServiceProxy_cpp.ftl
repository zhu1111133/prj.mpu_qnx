<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file   ${name?lower_case}_proxy.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 *  
 * \\brief  Function block model for ${name}
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_factory.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_proxy.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_serializer.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_mapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_e2econfig.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2smapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2sserializer.h"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list> 
namespace proxy
{

${name?cap_first}Proxy::${name?cap_first}Proxy(const HandleType& handle): BaseClass::Proxy()
{
<#if methods?has_content>
  <#assign x=255>
    // Initialize argument serializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
  <#list methods as method>
  <#assign inArgs=0>
  <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN"><#assign inArgs=1></#if></#if></#list>
    <#if (inArgs != 0)>
    // (de-)serializers and carriers for ${name} ${method.shortName}
    // due to unique_ptr for all functions:
    asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
    <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">
    ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype method.arguments[i].type/>>> sp_${method.shortName}_${method.arguments[i].shortName}(std::make_unique<${name?lower_case}_SD::Serializer_${method.shortName}_${method.arguments[i].shortName}>());
          </#if></#if>
    </#list>
    <#list x..0 as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">
        <#assign args=0><#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN"><#assign args=args+1></#if></#if></#list>
    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<${args}<#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN">, <@fulltype method.arguments[j].type/></#if></#if></#list>>> asc${args}p_${method.shortName}(std::make_unique<::com::serializer::ArgumentSerializerCarrier<${args}<#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN">, <@fulltype method.arguments[j].type/></#if></#if></#list>>>(std::move(sp_${method.shortName}_${method.arguments[i].shortName}), std::move(<#if args == 1> asc0up<#else> asc${args-1}p_${method.shortName}</#if>)));
      </#if></#if>
    </#list>
  </#if> 
  </#list>
</#if> 

<#assign components = []>
    // Create all components
    this->createProxy(handle, ${name}Cfg<#if (events?has_content) || (methods?has_content) ||(fields?has_content) >,</#if>
<#if events?has_content >
  <#if serviceId == "0x0">
    <#list events as event>
      <#assign components = components + ["this->" + event.shortName]>
        this->${event.shortName},
            "${event.shortName}",
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype event.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${event.shortName}>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(${name?cap_first}E2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "${event.shortName}"))<#if events?size-1!=event_index || methods?has_content || fields?has_content>,</#if>
    </#list>
  <#else>
    <#list sipevents as sipevent>
      <#assign components = components + ["this->" + sipevent.event.shortName]>
      <#if (sipevent.serializer)?? && sipevent.serializer == "SIGNAL-BASED">
        this->${sipevent.event.shortName},
            "${sipevent.event.shortName}",
            getS2SEventDeserializer_${name}_${sipevent.event.shortName}(static_cast<uint16_t>(handle.GetInstanceId())),
            getS2SEventConfig_${name}(static_cast<uint16_t>(handle.GetInstanceId()), ${sipevent.eventId}),
            getS2SE2ECheckerConfigs_${name}<#if sipevents?size-1!=sipevent_index || methods?has_content || fields?has_content>,</#if>
      <#else>
        this->${sipevent.event.shortName},
            "${sipevent.event.shortName}",
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype sipevent.event.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${sipevent.event.shortName}>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(${name?cap_first}E2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "${sipevent.event.shortName}"))<#if sipevents?size-1!=sipevent_index || methods?has_content || fields?has_content>,</#if>
      </#if>
    </#list>
  </#if>
</#if>
<#if methods?has_content>
  <#list methods as method>
    <#assign components = components + ["this->" + method.shortName]>
    <#assign x=255><#assign args=0><#list 0..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN"><#assign args=args+1></#if></#if></#list>
    <#assign ff><@isfireforgetmethod method/></#assign>
        this->${method.shortName},
            "${method.shortName}"<#if args != 0>, std::move(asc${args}p_${method.shortName})</#if>, ${name?cap_first}E2EConfig::getMethodProtector<#if ff != "FireForget">, ara::com::UniquePtr<::com::serializer::IDeserializer<Output${method.shortName}>>(std::make_unique<${name?lower_case}_SD::Deserializer_Output_${method.shortName}>()),${name?cap_first}E2EConfig::getMethodChecker</#if><#if methods?size-1!=method_index || fields?has_content>,</#if>
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <#assign components = components + ["this->" + field.shortName]>
        this->${field.shortName},
            "${field.shortName}",
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>()),
            ara::com::UniquePtr<::com::e2e::IE2EChecker>(${name?cap_first}E2EConfig::getChecker(static_cast<uint16_t>(handle.GetInstanceId()), "${field.shortName}")), ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>()), ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>()),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, <@fulltype field.type/>>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, <@fulltype field.type/>>>(ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()), ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))), ${name?cap_first}E2EConfig::getMethodProtector, ${name?cap_first}E2EConfig::getMethodChecker<#if fields?size-1!=field_index>,</#if>
  </#list>
</#if>
    );

    // Initialize all components
    BaseClass::init(${components?join(", ")});
}

${name?cap_first}Proxy::~${name?cap_first}Proxy()
{
    BaseClass::deinit(${components?join(", ")});
}

ara::core::Result<ara::com::ServiceHandleContainer<${name?cap_first}Proxy::HandleType>>
${name?cap_first}Proxy::FindService(ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::<#if serviceId == "0x0">IPC<#else>SOME_IP</#if>);
    return ::com::sd::Runtime::GetInstance().findService(instance, ${name}Cfg);
}

ara::core::Result<ara::com::ServiceHandleContainer<${name?cap_first}Proxy::HandleType>>
${name?cap_first}Proxy::FindService(ara::core::InstanceSpecifier specifier)
{
    ${name?cap_first}InstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().findService(specifier, ${name}Cfg);
}

ara::core::Result<ara::com::FindServiceHandle> ${name?cap_first}Proxy::StartFindService(
    ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    ::com::SetDeploymentType(instance, ::ara::com::DeploymentType::<#if serviceId == "0x0">IPC<#else>SOME_IP</#if>);
    return ::com::sd::Runtime::GetInstance().startFindService(handler, instance, ${name}Cfg);
}

ara::core::Result<ara::com::FindServiceHandle> ${name?cap_first}Proxy::StartFindService(
    ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    ${name?cap_first}InstanceSpecMapping::Init();
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, ${name}Cfg);
}

} // namespace proxy
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
