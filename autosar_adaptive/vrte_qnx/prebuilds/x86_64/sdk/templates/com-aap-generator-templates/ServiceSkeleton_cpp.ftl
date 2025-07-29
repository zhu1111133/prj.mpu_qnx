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
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This is part of the Scott Meyers singleton pattern which implies lazy initialization", true)
    // clang-format on
    static ::com::config::implicit::ProvidedServiceInstance ${name}_ProvidedImplicitServiceInstances
    {
        &(Get${name?cap_first}ServiceIntfCfg()),
        0U
    };
    return ${name}_ProvidedImplicitServiceInstances;
}

<@defineSkeletonComponents />

<#macro createComponents >
<#if events?has_content>
  <#list events as event>
        factory.createObject(this->${event.shortName}, 
                "${event.shortName}", 
                ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype event.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${event.shortName}>()), 
                std::function<ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype event.type/>>>(::com::InstanceId)>(getS2SEventSerializer_${name}_${event.shortName}));
  </#list>
</#if>
<#if methods?has_content>
  <#list methods as method>
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
    <#assign ff = isFireAndForgetMethod(method) />    
    <#assign outArgs = getMethodArgs(method, "OUT") />
    <#assign inArgs = getMethodArgs(method, "IN") />
        factory.createObject(this->executerInstance${method.shortName},
            "${method.shortName}",
            methodQueue_<#if inArgs?has_content>,
            std::move(adc${inArgs?size}p_${method.shortName})</#if><#if ff == false>,<#if outArgs?has_content>
            ara::com::UniquePtr<::com::serializer::ISerializer<Output${method.shortName}>>(std::make_unique<${name?lower_case}_SD::Serializer_Output_${method.shortName}>()),<#else>
            std::move(nps_Output_${method.shortName}),</#if>
            std::function<void(ara::core::ErrorCode)>(abortIfInvalidErrorCode_${method.shortName})</#if>);
  </#list>
</#if>
<#if fields?has_content>
  <#list fields as field>
    <#if field.hasGetter==true || field.hasSetter==true>
          factory.createObject(this->${field.shortName},
              "${field.shortName}",
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()),
              ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<1, <@fulltype field.type/>>>(ara::com::UniquePtr<::com::serializer::IDeserializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Deserializer_${field.shortName}>()), ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>>(std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>()))),
              methodQueue_);
    <#else>
        factory.createObject(this->${field.shortName},
            "${field.shortName}",
            ara::com::UniquePtr<::com::serializer::ISerializer<<@fulltype field.type/>>>(std::make_unique<${name?lower_case}_SD::Serializer_${field.shortName}>()));
    </#if>
  </#list>
</#if>
</#macro>

<#if methods?has_content>
  <#list methods as method>
    <#if !isFireAndForgetMethod(method)>
// Method to check for unmodelled application error codes for ${method.shortName}
// clang-format off
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: Static function overloading is not a case of concern for this rule.
static inline void abortIfInvalidErrorCode_${method.shortName}(ara::core::ErrorCode code){
// clang-format on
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
// clang-format off
/* RULECHECKER_comment(4, 1, check_max_number_of_called_functions, "Machine-generated code, the number of functions that are being called is not relevant because of the template creation.", true); */
/* RULECHECKER_comment(3, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(2, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
// clang-format on
void ${name?cap_first}Skeleton::init()
{
    // load the flatbuffer regardless of the binding
    static_cast<void>(::com::config::ClientFlatConfig::GetInstance());
    implicitInstance_ = Get${name?cap_first}ProvidedImplicitServiceInstances();
    implicitInstance_.instanceId_ = instanceIdContainer_.front().getInstanceId();
    providedInstance_ = ::com::config::Service::GetProvidedInstance(instanceIdContainer_.front(), implicitInstance_);

    // Check that the Instance is valid (configured)
    auto isValid{::com::config::Service::isValid(providedInstance_)};
    if(!isValid)
    {
        // keyword-check-suppress
        throw std::runtime_error(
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

    // Initialize argument deserializer carriers
    ara::com::UniquePtr<::com::serializer::ArgumentDeserializerCarrier<0>> adc0up;
  <#list methods as method>
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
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
    adc0up = std::make_unique<::com::serializer::ArgumentDeserializerCarrier<0>>();
    <#assign processedTypes = [] />
    <#assign last_adc>adc0up</#assign>
    <#assign index = 1 />
    // clang-format off
    <#list inArgs?reverse as arg>
      <#assign type><@fulltype arg.type/></#assign>
      <#assign processedTypes = [ type ] + processedTypes />
      <#assign adc_type>::com::serializer::ArgumentDeserializerCarrier<${index}, ${processedTypes?join(", ")}></#assign>
    // coverity[autosar_cpp14_a18_5_8_violation] Creating this variable directly where it is used instead of moving will over-complicate the code, the object will still be allocated on heap
    ara::com::UniquePtr<${adc_type}> adc${index}p_${method.shortName}(std::make_unique<${adc_type}>(std::make_unique<${name?lower_case}_SD::Deserializer_${method.shortName}_${arg.shortName}>(), std::move(${last_adc})));
      <#assign last_adc>adc${index}p_${method.shortName}</#assign>
      <#assign index += 1>
    </#list>
    // clang-format on
    </#if> 
  </#list>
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
        // clang-format off
        // Rationale for [NULL_RETURNS] and [cert_exp34_c_violation]: instance.get() does not return nullptr because someip::ProvidedServiceInstance* 
        // exists in types of ProvidedInstance variant which is checked in the :com::config::Service::isValid(providedInstance_) function beforehand.
        // Also the existence of a valid instance hold in *providedInstance_ is checked in the isValid function.
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::implicit::ProvidedServiceInstance*>())};
        // clang-format on
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IMPLICIT> factory{*providedInstance};
        <@createComponents />
        break;
    }
    case ::com::config::VariantIndex::kIpc:
    {
        // clang-format off
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::ipc::ProvidedServiceInstance*>())};
        // clang-format on
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::IPC> factory{*providedInstance};
        <@createComponents />
        break;
    }
    case ::com::config::VariantIndex::kSomeip:
    {
        // clang-format off
        // coverity[NULL_RETURNS] possible nullptr returns are checked beforehand in the code. Refer to the rational in code before.
        // coverity[cert_exp34_c_violation] possible nullptr access is prevented by the beforehand check for possible nullptr in the code. Refer to the rational in code before.
        auto providedInstance{*(providedInstance_.get<const ::com::config::someip::ProvidedServiceInstance*>())};
        // clang-format on
        ::com::service_deployment::SkeletonFactory<::ara::com::NetworkBindingEnum::SOME_IP> factory{*providedInstance};
        <@createComponents />
        break;
    }
    default:;
    }

    <#if methods?has_content>
    // Register processing functions for methods
    <#list methods as method>    
        <#assign x=255>
        <#assign ii=1> 
    executerInstance${method.shortName}.RegisterProcessingFunction(std::bind(&${name?cap_first}Skeleton::${method.shortName}, this<#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN">, std::placeholders::_${ii} <#assign ii=ii+1></#if></#if></#list> ));
    </#list>
    </#if>

    // Initialize all components
    <#list components as component>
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
// clang-format off
/* RULECHECKER_comment(4, 1, check_max_maintainable_code_lines, "Machine-generated so complexity is not relevant", true); */
/* RULECHECKER_comment(3, 1, check_max_instructions, "Machine-generated code, the number of instructions is not complexity relevant, it is imposed by the current architecture.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Machine-generated code, the cyclomatic complexity is imposed by the current architecture.", true) */
// clang-format on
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
