<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file   ${name?lower_case}_skeleton.cpp
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief   Function block model for ${name}
 *
 */
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_factory.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_skeleton.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_mapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_serializer.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_e2econfig.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2smapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2sserializer.h"
#include "config/Service.hpp"
#include "utils/Logger.hpp"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
using Logger = ::com::utils::Logger;

</#list>
namespace skeleton
{

${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    ${name?cap_first}InstanceSpecMapping::Init();
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

void ${name?cap_first}Skeleton::init()
{
<#if serviceId == "0x0">
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::IPC);
    if (${name}Cfg.getIpcProvidedServiceInstance() == nullptr)
<#else>
    ::com::SetDeploymentType(instanceIdContainer_.front(), ::ara::com::DeploymentType::SOME_IP);
    if (${name}Cfg.getSomeIpProvidedServiceInstance(instanceIdContainer_[0]) == nullptr)
</#if>
    {
       Logger::GetInstance().LogError()
            << "Failed to get configuration when initializing skeleton with instance ID "
            << static_cast<uint32_t>(instanceIdContainer_[0])
            << ".";
        ara::com::ComErrorDomain ComErr;
        ComErr.ThrowAsException(ara::com::ComErrc::kNetworkBindingFailure);
    }
<#assign fields_have_methods = false>
<#list fields as field><#if field.hasGetter==true || field.hasSetter==true><#assign fields_have_methods = true><#break></#if></#list>
<#if methods?has_content || fields_have_methods>
  <#assign x=255>
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent)
    {
        std::string processName = ::pipc::sd::Runtime::GetInstance().getProcessId();
        if (!processName.empty() && processName.front() == '/')
        {
            processName = processName.substr(1U);
        }
        for (auto itr = instanceIdContainer_.begin(); itr != instanceIdContainer_.end(); ++itr)
        {
            if (${name?cap_first}E2EConfig::hasE2EMethods(static_cast<uint16_t>(*itr), processName))
            {
                ara::com::ComErrorDomain ComErr;
                ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
            }
        }
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
  <#list methods as method>
    <#assign inArgs=0>
    <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN"><#assign inArgs=1></#if></#if></#list>
    <#if (inArgs != 0)>
    // (de-)serializers and carriers for ${name} ${method.shortName}
    //due to unique_ptr for all functions:
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    <#assign x=255>
    <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">
    ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype method.arguments[i].type/>>> dp_${method.shortName}_${method.arguments[i].shortName}(std::make_unique<${name?lower_case}_SD::Deserializer_${method.shortName}_${method.arguments[i].shortName}>());
    </#if></#if></#list>
    <#list x..0 as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">
      <#assign args=0><#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN"><#assign args=args+1></#if></#if></#list>
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<${args}<#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN">, <@fulltype method.arguments[j].type/></#if></#if></#list>>> adc${args}p_${method.shortName}(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<${args}<#list i..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN">, <@fulltype method.arguments[j].type/></#if></#if></#list>>>(std::move(dp_${method.shortName}_${method.arguments[i].shortName}), std::move(<#if args == 1> adc0up<#else> adc${args-1}p_${method.shortName}</#if>)));
      </#if></#if>
    </#list>
    </#if> 
  </#list>
</#if> 
    
    auto& instanceIdentifier = instanceIdContainer_.front();
    auto result = ::com::sd::Runtime::GetInstance().registerSkeleton(instanceIdentifier, ${name}Cfg);
    if (!result.HasValue())
    {
        // {SWS_CM_10410}
        throw std::runtime_error(
            std::string{"Skeleton with ID "}
            .append(std::to_string(${name?cap_first}::GetServiceIdentifier())).append("(")
            .append(instanceIdentifier)
            .append(") instance id not configured or already registered.")
            .c_str()
        );
    }

<#assign components = []>
    // Create all components
    createSkeleton(${name}Cfg<#if (events?has_content) || (methods?has_content) ||(fields?has_content) >,</#if>
<#if events?has_content>
  <#if serviceId == "0x0">
    <#list events as event>
      <#assign components = components + ["this->" + event.shortName]>
        this->${event.shortName},
            "${event.shortName}",
            ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype event.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${event.shortName}>()),
            ${name?cap_first}E2EConfig::getProtector<#if events?size-1!=event_index || methods?has_content || fields?has_content>,</#if>
    </#list>
  <#else>
    <#list sipevents as sipevent>
      <#assign components = components + ["this->" + sipevent.event.shortName]>
      <#if (sipevent.serializer)?? && sipevent.serializer == "SIGNAL-BASED">
        this->${sipevent.event.shortName},
            "${sipevent.event.shortName}",
            getS2SEventSerializer_${name}_${sipevent.event.shortName},
            getS2SEventConfig_${name},
            getS2SE2EProtectorConfigs_${name}<#if sipevents?size-1!=sipevent_index || methods?has_content || fields?has_content>,</#if>
      <#else>
        this->${sipevent.event.shortName},
            "${sipevent.event.shortName}",
            ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype sipevent.event.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${sipevent.event.shortName}>()),
            ${name?cap_first}E2EConfig::getProtector<#if sipevents?size-1!=sipevent_index || methods?has_content || fields?has_content>,</#if>
      </#if>
    </#list>
  </#if>
</#if>
<#if methods?has_content>
  <#list methods as method>
    <#assign components = components + ["this->executerInstance" + method.shortName]>
    <#assign x=255><#assign args=0><#list 0..x as j><#if method.arguments[j]?has_content><#if method.arguments[j].direction == "IN"><#assign args=args+1></#if></#if></#list>
        <#assign ff><@isfireforgetmethod method/></#assign>
        this->executerInstance${method.shortName},
            "${method.shortName}",
            methodQueue_<#if (args != 0)>,
            std::move(adc${args}p_${method.shortName})</#if>,
            ${name?cap_first}E2EConfig::getMethodChecker<#if ff != "FireForget">,
            ara::com::UniquePtr<::com::serializer::ISerializer<Output${method.shortName}>>(std::make_unique<${name?lower_case}_SD::Serializer_Output_${method.shortName}>()),
            ${name?cap_first}E2EConfig::getMethodProtector</#if><#if methods?size-1!=method_index || fields?has_content>,</#if>
  </#list>
</#if>
<#if fields?has_content>
  <#assign fields_have_methods = false>
  <#list fields as field><#if field.hasGetter==true || field.hasSetter==true><#assign fields_have_methods = true><#break></#if></#list>
  <#list fields as field>
    <#if fields_have_methods==true>
      <#assign components = components + ["this->" + field.shortName]>
          this->${field.shortName},
              "${field.shortName}",
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ${name?cap_first}E2EConfig::getProtector,
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              ${name?cap_first}E2EConfig::getMethodChecker,
              ${name?cap_first}E2EConfig::getMethodProtector,
              methodQueue_ <#if fields?size-1!=field_index>,</#if>
    <#else>
      <#assign components = components + ["this->" + field.shortName]>
        this->${field.shortName},
            "${field.shortName}",
            ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
            ${name?cap_first}E2EConfig::getProtector<#if fields?size-1!=field_index>,</#if>
    </#if>
  </#list>
</#if>
    );

    <#if methods?has_content>
    // Register processing functions for methods
    <#list methods as method>    
        <#assign x=255>
        <#assign ii=1> 
    executerInstance${method.shortName}.RegisterProcessingFunction(std::bind(&${name?cap_first}Skeleton::${method.shortName}, this<#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">, std::placeholders::_${ii} <#assign ii=ii+1></#if></#if></#list> ));
    </#list>
    </#if>

    // Initialize all components
    BaseClass::init(${components?join(", ")});
}

${name?cap_first}Skeleton::~${name?cap_first}Skeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(instanceIdContainer_.front(), ${name}Cfg);

    BaseClass::deinit(${components?join(", ")});
}

ara::core::Result<void> ${name?cap_first}Skeleton::OfferService()
{
    ara::core::Result<void> result = BaseClass::startOffer(${components?join(", ")});
    if (!result.HasValue())
    {
        return result;
    }

    ::com::sd::Runtime::GetInstance().offerService(instanceIdContainer_.front(), ${name}Cfg);

    return ara::core::Result<void>{};
}

void ${name?cap_first}Skeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(instanceIdContainer_.front(), ${name}Cfg);

    BaseClass::stopOffer(${components?join(", ")});
}

} // namespace skeleton
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
