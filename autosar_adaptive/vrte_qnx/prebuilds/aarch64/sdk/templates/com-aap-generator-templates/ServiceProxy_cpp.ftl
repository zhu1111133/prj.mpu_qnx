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
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_proxy.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_serializer.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_mapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2sserializer.h"

#include "config/Service.hpp"
#include "utils/Logger.hpp"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list> 
namespace proxy
{
using Logger = ::com::utils::Logger;

// Method to get config container with all required service instances for implicit
<#-- Tested in Proxy_app1_CT.cpp ImplicitServiceElements -->
static ::com::config::implicit::RequiredServiceInstance& Get${name?cap_first}RequiredImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::RequiredServiceInstance ${name}_RequiredImplicitServiceInstances
    {
        &(Get${name?cap_first}ServiceIntfCfg()),
        0U
    };
    return ${name}_RequiredImplicitServiceInstances;
}

<@defineSomeipTransformationPropsComponents />
<@defineProxyComponents />

<#macro createComponents deploymentType>
        // turn off clang-format check for the below generated code, because it may exceed the line length limitation.
        /* clang-format off */
<#-- Variable holding the deploymentType configured, which will be passed as an argument to the Deserializer constructor. -->
<#local deploymentTypeConfig = "ara::com::DeploymentType::IMPLICIT">
<#if deploymentType == "IPC">
  <#local deploymentTypeConfig = "ara::com::DeploymentType::IPC">
<#elseif deploymentType == "SOMEIP">
  <#local deploymentTypeConfig = "ara::com::DeploymentType::SOME_IP">
</#if>
<#if events?has_content>
  <#list events as event>
    <@generateSerializerComponentSettings name event.shortName deploymentType/>
        factory.createObject(this->${event.shortName},
                             "${event.shortName}",
                             ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype event.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Deserializer_${event.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),
                             std::function<ara::com::UniquePtr<::com::serializer::IS2SDeserializer<<@fulltype event.type/>>>(
                                 ::com::InstanceId)>(getS2SEventDeserializer_${name}_${event.shortName}));
  </#list>
</#if>
<#if methods?has_content>
        // Initialize argument serializer carriers
        ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>> asc0up;
  <#list methods as method>
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
    <#assign ff = isFireAndForgetMethod(method) />
    <#assign outArgs = getMethodArgs(method, "OUT") />
    <#assign inArgs = getMethodArgs(method, "IN") />
    <#assign supportsTlv = false />
    <#if ff == false && outArgs?has_content == false>
        ara::com::UniquePtr<::com::serializer::IDeserializer<Output${method.shortName}>> npd_Output_${method.shortName}(nullptr);
    </#if>
    <#if inArgs?has_content>
        // (de-)serializers and carriers for ${name} ${method.shortName}
        // due to unique_ptr for all functions:
        asc0up = std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>();
        <#assign index = 1 />
        <#assign processedTypes = [] />
        <#assign last_asc>asc0up</#assign>
        <#list inArgs?reverse as arg>
          <#assign type><@fulltype arg.type/></#assign>
          <#assign processedTypes = [ type ] + processedTypes />
          <#assign tlvDataId = findTlvMethodArgumentDataId(method.shortName, arg.shortName)>
          <#assign asc_type>::com::serializer::ArgumentSerializerCarrier<${index}, ${processedTypes?join(", ")}></#assign>
          <@generateSerializerComponentSettings name method.shortName+"_call_props" deploymentType/>
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<${asc_type}> asc${index}p_${method.shortName}(
            std::make_unique<${asc_type}>(
                std::make_unique<${name?lower_case}_SD::Serializer_${method.shortName}_${arg.shortName}>(
                    ${settings},
                    ${deploymentTypeConfig}),
                std::move(${last_asc})<#if tlvDataId gte 0>, ${settings}, static_cast<uint16_t>(${tlvDataId})</#if>));
          <#assign last_asc>asc${index}p_${method.shortName}</#assign>
          <#assign index += 1>
        </#list>
    </#if>
        <@generateSerializerComponentSettings name method.shortName+"_return_props" deploymentType/>
        factory.createObject(this->${method.shortName},
                             "${method.shortName}"<#if inArgs?has_content>,
                             std::move(asc${inArgs?size}p_${method.shortName})</#if><#if !ff>,<#if outArgs?has_content>
                             ara::com::UniquePtr<::com::serializer::IDeserializer<Output${method.shortName}>>(
                                 std::make_unique<${name?lower_case}_SD::Deserializer_Output_${method.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),<#else>
                             std::move(npd_Output_${method.shortName}),</#if>
                             std::function<ara::core::ErrorCode(uint64_t, uint32_t)>(${method.shortName}_ResolveErrorCode)</#if><#if inArgs?has_content>,
            <#list inArgs as arg>
                <#-- Verify if the first argument contains a TLV data identifier. If it does, then this method supports processing TLV data. -->
                <#assign tlvDataId = findTlvMethodArgumentDataId(method.shortName, arg.shortName)>
                <#if tlvDataId != -1><#assign supportsTlv = true></#if>
                <#break>
            </#list>
                             <#if supportsTlv>true<#else>false</#if></#if>);
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <@generateSerializerComponentSettings name field.shortName deploymentType/>
        factory.createObject(
            this->${field.shortName},
            "${field.shortName}",
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(
                std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>(
                    ${settings},
                    ${deploymentTypeConfig})),
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(
                std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>(
                    ${settings},
                    ${deploymentTypeConfig})),
            ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(
                std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>(
                    ${settings},
                    ${deploymentTypeConfig})),
            ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<1, <@fulltype field.type/>>>(
                std::make_unique<::com::serializer::ArgumentSerializerCarrier<1, <@fulltype field.type/>>>(
                    ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(
                        std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>(
                            ${settings},
                            ${deploymentTypeConfig})),
                    ara::com::UniquePtr<::com::serializer::ArgumentSerializerCarrier<0>>(
                        std::make_unique<::com::serializer::ArgumentSerializerCarrier<0>>()))));
  </#list>
</#if>
        /* clang-format on */
</#macro>

<#-- Generate a back resolution function for each method referencing application errors -->
<#if methods?has_content>
  <#list methods as method>
    <#if !isFireAndForgetMethod(method)>
    <#assign knownApErrors = getKnownApplicationErrors(method) />
<#-- Tested in ProxyAppError_CT.cpp ResolveErrorCode, ResolveErrorCodeErrorset -->
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline ara::core::ErrorCode ${method.shortName}_ResolveErrorCode(uint64_t domainId, int32_t conditionId)
{
    ara::core::ErrorCode returnValue{ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError)};
    switch (domainId)
    {
      <#-- Get all application errors and referenced domains known by this method -->
    <#if knownApErrors?has_content>
      <#assign knownErrorDomains = [] />
      <#list knownApErrors as ApError>
        <#if knownErrorDomains?seq_contains(ApError.errorDomain)>
        <#else>
          <#assign knownErrorDomains = knownErrorDomains + [ApError.errorDomain] />
        </#if>
      </#list>
      <#-- Create a case for each error domain -->
      <#list knownErrorDomains as knownErrorDomain>
        <#assign namespacesOfErrorDomain = [] />
        <#list knownErrorDomain.namespaces as namespace>
          <#assign namespacesOfErrorDomain = namespacesOfErrorDomain + [namespace.symbol]/>
        </#list>
    case ${namespacesOfErrorDomain?join("::")}::Get${knownErrorDomain.shortName}ErrorDomain().Id():
    {
        ara::core::ErrorDomain::CodeType ${knownErrorDomain.shortName}_errorCondition = static_cast<ara::core::ErrorDomain::CodeType>(conditionId);

        switch (${knownErrorDomain.shortName}_errorCondition)
        {
        <#-- Create a case for each modelled application error of this error domain referenced by the method -->
        <#list knownApErrors as ApError>
          <#if ApError.errorDomain == knownErrorDomain>
        case static_cast<ara::core::ErrorDomain::CodeType>(${namespacesOfErrorDomain?join("::")}::${knownErrorDomain.shortName}Errc::${ApError.shortName}):
        {
            returnValue = ara::core::ErrorCode(${namespacesOfErrorDomain?join("::")}::${knownErrorDomain.shortName}Errc::${ApError.shortName});
            break;
        }
          </#if>
        </#list>
        // Unknown error condition can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
        default:
        {
            break;
        }
        };
        break;
    }
      </#list>
    </#if>
    // Unknown error domain can be considered as unmodelled ErrorCode acc. to SWS_CM_10447
    default:
    {
        static_cast<void>(conditionId);
        break;
    }
    };
    return returnValue;
}

    </#if>
  </#list>
</#if>
/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
${name?cap_first}Proxy::${name?cap_first}Proxy(const HandleType& handle): BaseClass::Proxy()
{
    // Abort on DDS instance identifier
    if (handle.GetInstanceId().getDeploymentType() == ara::com::DeploymentType::DDS)
    {
        ara::core::Abort("DDS-configuration not supported for Interface ${name?cap_first}\n");
    }

    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{Get${name?cap_first}RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = handle.GetInstanceId().getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(handle.GetInstanceId(), implicitInstance)};

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(requiredInstance)};
    if (!isValid)
    {
        // keyword-check-suppress
        ara::core::ErrorCode(ara::com::ComErrc::kErroneousFileHandle).ThrowAsException();
    }

    auto grantResult{::com::sd::Runtime::GetInstance().checkProxyGrant(requiredInstance)};
    if (!grantResult.HasValue())
    {
        Logger::GetInstance().LogError() << "Error during Proxy Creation: " << grantResult.Error().Message();
        // keyword-check-suppress
        grantResult.Error().ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(requiredInstance.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        auto instance{ara::core::get<const ::com::config::implicit::RequiredServiceInstance*>(requiredInstance)};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*instance};
        <@createComponents "IMPLICIT" />
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        auto instance{ara::core::get<const ::com::config::ipc::RequiredServiceInstance*>(requiredInstance)};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::IPC> factory{*instance};
        <@createComponents "IPC" />
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        auto instance{ara::core::get<const ::com::config::someip::RequiredServiceInstance*>(requiredInstance)};
        ::com::service_deployment::ProxyFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*instance};
        <@createComponents "SOMEIP" />
        break;
    }
    case ::com::config::VariantIndex::kDds:
        // currently not supported yet
    default:;
    }

    <#list components as component>
    // coverity[cert_exp34_c_violation] nullptr component for dds will not occur, because for the DDS case the function already aborted in the beginning.
    // coverity[FORWARD_NULL] nullptr component for dds will not occur, because for the DDS case the function already aborted in the beginning.
    BaseClass::initComponent(${component});
    </#list>
}

${name?cap_first}Proxy::~${name?cap_first}Proxy()
{
    <#list components as component>
    BaseClass::deinitComponent(${component});
    </#list>
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

<#-- Tested in Proxy_app1_CT.cpp IPC_TestFindServiceWithInstanceIdentifier, Implicit_TestFindServiceWithInstanceIdentifier -->
ara::core::Result<ara::com::ServiceHandleContainer<${name?cap_first}Proxy::HandleType>>
${name?cap_first}Proxy::FindService(ara::com::InstanceIdentifier instance)
{
    // Abort on DDS instance identifier
    if (instance.getDeploymentType() == ara::com::DeploymentType::DDS)
    {
        ara::core::Abort("DDS-configuration not supported for Interface ${name?cap_first}\n");
    }

    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{Get${name?cap_first}RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    // coverity[MISSING_COPY_OR_ASSIGN] QNX vector has no copy_construction.
    return ::com::sd::Runtime::GetInstance().findService(requiredInstance);
}

<#-- Tested in Proxy_app1_CT.cpp SOMEIP_TestFindServiceWithInstanceSpecifier, IPC_TestFindServiceWithInstanceSpecifier -->
ara::core::Result<ara::com::ServiceHandleContainer<${name?cap_first}Proxy::HandleType>>
${name?cap_first}Proxy::FindService(ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().findService(specifier, "${fullInterfaceName}");
}

<#-- Tested in Proxy_app1_CT.cpp IPC_TestFindServiceWithInstanceSpecifier -->
ara::core::Result<ara::com::FindServiceHandle> ${name?cap_first}Proxy::StartFindService(
    ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
    ara::com::InstanceIdentifier instance)
{
    // Abort on DDS instance identifier
    if (instance.getDeploymentType() == ara::com::DeploymentType::DDS)
    {
        ara::core::Abort("DDS-configuration not supported for Interface ${name?cap_first}\n");
    }

    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    auto implicitInstance{Get${name?cap_first}RequiredImplicitServiceInstances()};
    implicitInstance.instanceId_ = instance.getInstanceId();
    auto requiredInstance{::com::config::Service::GetRequiredInstance(instance, implicitInstance)};
    return ::com::sd::Runtime::GetInstance().startFindService(handler, requiredInstance);
}

<#-- Tested in Proxy_app1_CT.cpp SOMEIP_TestStartFindServiceWithInstanceSpecifierAndStop, IPC_TestStartFindServiceWithInstanceSpecifierAndStop -->
ara::core::Result<ara::com::FindServiceHandle> ${name?cap_first}Proxy::StartFindService(
    ara::com::FindServiceHandler<${name?cap_first}Proxy::HandleType> handler,
    ara::core::InstanceSpecifier specifier)
{
    return ::com::sd::Runtime::GetInstance().startFindService(handler, specifier, "${fullInterfaceName}");
}

} // namespace proxy
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
