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
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_skeleton.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_mapping.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_serializer.h"
#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_s2sserializer.h"
#include "ara/core/abort.h"
#include "utils/Logger.hpp"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list>
namespace skeleton
{
using Logger = ::com::utils::Logger;

// Method to get config container with all provided service instances for implicit
<#--- Tested in Skeleton_CT_general.cpp ImplicitServiceElements --->
static ::com::config::implicit::ProvidedServiceInstance& Get${name?cap_first}ProvidedImplicitServiceInstances()
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    static ::com::config::implicit::ProvidedServiceInstance ${name}_ProvidedImplicitServiceInstances
    {
        &(Get${name?cap_first}ServiceIntfCfg()),
        0U
    };
    return ${name}_ProvidedImplicitServiceInstances;
}

<@defineSomeipTransformationPropsComponents />
<@defineSkeletonComponents />

<#macro createComponents deploymentType>
        // turn off clang-format check for the below generated code, because it may exceed the line length limitation.
        /* clang-format off */
<#-- Variable holding the deploymentType configured, which will be passed as an argument to the Serializer constructor. -->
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
                             ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype event.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_${event.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),
                             std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype event.type/>>>(
                                 ::com::InstanceId)>(getS2SEventSerializer_${name}_${event.shortName}));
  </#list>
</#if>
<#if methods?has_content>
        ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
  <#list methods as method>
    <#-- SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON -->
    <#assign ff = isFireAndForgetMethod(method) />    
    <#assign outArgs = getMethodArgs(method, "OUT") />
    <#assign inArgs = getMethodArgs(method, "IN") />
    <#if ff == false && outArgs?size == 0>
        // Null pointer for the output serializer of request/response method without return type
        ara::com::UniquePtr<::com::serializer::ISerializer<Output${method.shortName}>> nps_Output_${method.shortName}(nullptr);
    </#if>
    <#if inArgs?has_content>
        // (de-)serializers and carriers for ${name} ${method.shortName}
        //due to unique_ptr for all functions:
        <#-- Verify if the first argument contains a TLV data identifier. If it does, then pass the settings to ArgumentDeserializerCarrier<0>(). -->
        <@generateSerializerComponentSettings name method.shortName+"_call_props" deploymentType/>
        <#assign isTlvDataIdPresent = findTlvMethodArgumentDataId(method.shortName, inArgs[0].shortName)>
        adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(<#if isTlvDataIdPresent gte 0>${settings}</#if>);
        <#assign processedTypes = [] />
        <#assign last_adc>adc0up</#assign>
        <#assign index = 1 />
        <#list inArgs?reverse as arg>
          <#assign type><@fulltype arg.type/></#assign>
          <#assign processedTypes = [ type ] + processedTypes />
          <#assign tlvDataId = findTlvMethodArgumentDataId(method.shortName, arg.shortName)>
          <#assign adc_type>::com::serializer::ArgumentDeserializerCarrier<${index}, ${processedTypes?join(", ")}></#assign>
        // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
        ara::com::UniquePtr<${adc_type}> adc${index}p_${method.shortName}(
            std::make_unique<${adc_type}>(
                std::make_unique<${name?lower_case}_SD::Deserializer_${method.shortName}_${arg.shortName}>(
                    ${settings},
                    ${deploymentTypeConfig}),
                std::move(${last_adc})<#if tlvDataId gte 0>, static_cast<uint16_t>(${tlvDataId})</#if>));
          <#assign last_adc>adc${index}p_${method.shortName}</#assign>
          <#assign index += 1>
        </#list>
    </#if>
        <@generateSerializerComponentSettings name method.shortName+"_return_props" deploymentType/>
        factory.createObject(this->executerInstance${method.shortName},
                             "${method.shortName}",
                             methodQueue_<#if inArgs?has_content>,
                             std::move(adc${inArgs?size}p_${method.shortName})</#if><#if ff == false>,<#if outArgs?has_content>
                             ara::com::UniquePtr<::com::serializer::ISerializer<Output${method.shortName}>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_Output_${method.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),<#else>
                             std::move(nps_Output_${method.shortName}),</#if>
                             std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_${method.shortName})</#if>);
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <@generateSerializerComponentSettings name field.shortName deploymentType/>
    <#if field.hasGetter==true || field.hasSetter==true>
        factory.createObject(this->${field.shortName},
                             "${field.shortName}",
                             ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),
                             ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),
                             ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})),
                             ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(
                                 std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(
                                     ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(
                                         std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>(
                                             ${settings},
                                             ${deploymentTypeConfig})),
                                     ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(
                                         std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>(
                                             ${settings})))),
                             methodQueue_);
    <#else>
        factory.createObject(this->${field.shortName},
                             "${field.shortName}",
                             ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(
                                 std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>(
                                     ${settings},
                                     ${deploymentTypeConfig})));
    </#if>
  </#list>
</#if>
        /* clang-format on */
</#macro>

<#if methods?has_content>
  <#list methods as method>
    <#if !isFireAndForgetMethod(method)>
// Method to check for unmodelled application error codes for ${method.shortName}
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_${method.shortName}(ara::core::ErrorCode code){
    <#-- Create an array entry for each known application error -->
    <#assign knownApErrors = getKnownApplicationErrors(method) />
    std::array<ara::core::ErrorCode, ${knownApErrors?size}> knownErrors{
    <#list knownApErrors as ApError>
      <#assign namespacesOfApError = [] />
      <#list ApError.errorDomain.namespaces as namespace>
        <#assign namespacesOfApError = namespacesOfApError + [namespace.symbol]/>
      </#list>
        ara::core::ErrorCode(${namespacesOfApError?join("::")}::${ApError.errorDomain.shortName}Errc::${ApError.shortName})<#if ApError?has_next>,</#if>
    </#list>
    };

    for (const ara::core::ErrorCode& error : knownErrors)
    {
        if (code == error)
        {
            return;
        }
    }

    // According to SWS_CM_10447 treating an unmodelled ApApplicationError as Violation
    // Violation handled via ara::core::Abort according to SWS_CORE_00003
    ara::core::Abort("Method result contains unmodelled ApApplicationError\n");
}

    </#if>
  </#list>
</#if>

<#--- Implicit tested in SkeletonWithAppErrors_CT.cpp SingleDomainReturnValue --->
${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceID, mode)
{
    init();
}

<#--- Implicit tested in Skeleton_CT_general.cpp SOMEIP_SkeletonConstructionInstanceSpecifier, IPC_SkeletonConstructionInstanceSpecifier
      Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode)
    : BaseClass(mode)
{
    constructSkeletonWithInstanceSpecifier(instanceSpec);
    init();
}

<#--- Implicit tested in Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
${name?cap_first}Skeleton::${name?cap_first}Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode)
    : BaseClass(instanceIDs, mode)
{
    init();
}

<#--- Implicit tested in Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
/* RULECHECKER_comment(3, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(1, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
void ${name?cap_first}Skeleton::init()
{
    // Abort on DDS instance identifier
    for (const auto& instanceID : instanceIdContainer_)
    {
        if (instanceID.getDeploymentType() == ara::com::DeploymentType::DDS)
        {
            ara::core::Abort("DDS-configuration not supported for Interface ${name?cap_first}\n");
        }
    }

    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = Get${name?cap_first}ProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // coverity[CHECKER_FOR_THROW_OPERATOR] Throw is allowed by AUTOSAR specification, and is used to notify the user of constructor generation failures.
        throw std::runtime_error( // keyword-check-suppress
            std::string{"Instance ID for ${name?cap_first} Skeleton not configured."}
            .c_str()
        );
    }

<#assign fields_have_methods = false>
<#list fields as field><#if field.hasGetter==true || field.hasSetter==true><#assign fields_have_methods = true><#break></#if></#list>
<#if methods?has_content || fields_have_methods>
  <#assign x=255>
    // Check processing mode and check if skeleton has e2e methods
    if (methodQueue_.getMethodMode() == ara::com::MethodCallProcessingMode::kEvent && ::com::config::Service::HasE2EMethods(providedInstance_))
    {
        ara::com::ComErrorDomain ComErr;
        // keyword-check-suppress
        ComErr.ThrowAsException(ara::com::ComErrc::kWrongMethodCallProcessingMode);
    }

    // Set the method queue's E2E error handler
    methodQueue_.setE2EErrorHandler([this](auto... params){E2EErrorHandler(params...);});
</#if>

    auto result{::com::sd::Runtime::GetInstance().registerSkeleton(providedInstance_)};
    if (!result.HasValue())
    {
      auto error{result.Error()};
      Logger::GetInstance().LogError() << "Error during Skeleton registration: " << error.Message();
      // keyword-check-suppress
      error.ThrowAsException();
    }

    switch (static_cast<::com::config::VariantIndex>(providedInstance_.index()))
    {
    case ::com::config::VariantIndex::kImplicit:
    {
        auto providedInstance{ara::core::get<const ::com::config::implicit::ProvidedServiceInstance*>(providedInstance_)};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        <@createComponents "IMPLICIT" />
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        auto providedInstance{ara::core::get<const ::com::config::ipc::ProvidedServiceInstance*>(providedInstance_)};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        <@createComponents "IPC" />
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        auto providedInstance{ara::core::get<const ::com::config::someip::ProvidedServiceInstance*>(providedInstance_)};
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        <@createComponents "SOMEIP" />
        break;
    }
    case ::com::config::VariantIndex::kDds:
        // currently not supported yet
    default:;
    }

    <#if methods?has_content>
    // Register processing functions for methods
    <#list methods as method>    
        <#assign x=255>
        <#assign ii=1> 
    executerInstance${method.shortName}.RegisterProcessingFunction(std::bind(&${name?cap_first}Skeleton::${method.shortName}, this<#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">, std::placeholders::_${ii}<#assign ii=ii+1></#if></#if></#list>));
    </#list>
    </#if>

    // Initialize all components
    <#list components as component>
    // coverity[cert_exp34_c_violation] nullptr component for dds will not occur, because for the DDS case the function already aborted in the beginning.
    // coverity[FORWARD_NULL] nullptr component for dds will not occur, because for the DDS case the function already aborted in the beginning.
    BaseClass::initComponent(${component});
    </#list>
}

<#--- Tested in Skeleton_CT_general.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
${name?cap_first}Skeleton::~${name?cap_first}Skeleton()
{
    ::com::sd::Runtime::GetInstance().unregisterSkeleton(providedInstance_);

    BaseClass::deinit();
    <#list components as component>
    BaseClass::deinitComponent(${component});
    </#list>
    ::pipc::sd::Runtime::GetInstance().threadSync();
}

<#--- Tested in Skeleton_CT_general.cpp OfferService --->
/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
ara::core::Result<void> ${name?cap_first}Skeleton::OfferService()
{
    BaseClass::init();
    <#list components as component>
    {
      ara::core::Result<void> result{BaseClass::offerComponent(${component})};
      if (!result.HasValue())
      {
          return result;
      }
    }
    </#list>

    ::com::sd::Runtime::GetInstance().offerService(providedInstance_);

    return ara::core::Result<void>{};
}

<#--- Tested in Skeleton_CT_general.cpp StopOfferService --->
void ${name?cap_first}Skeleton::StopOfferService()
{
    ::com::sd::Runtime::GetInstance().stopOfferService(providedInstance_);

    <#list components as component>
    BaseClass::stopOfferComponent(${component});
    </#list>
    BaseClass::deinit();
}

} // namespace skeleton
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
