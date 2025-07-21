<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file  ${name?lower_case}_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */
<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_SKELETON_H_INCLUDED
#define ${namespaces}${name?upper_case}_SKELETON_H_INCLUDED


#include "<#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list>${name?lower_case}_common.h"
#include "ara/runtime.h"
<#assign fields_has_methods = false>
<#list fields as field><#if field.hasGetter==true || field.hasSetter==true><#assign fields_has_methods = true><#break></#if></#list>
<#if methods?has_content || fields_has_methods>
#include "service_deployment/SkeletonWithMethods.hpp"
<#else>
#include "service_deployment/Skeleton.hpp"
</#if>
#include "ara/com/e2e/types.h"

<#if events?has_content >
#include "ara/com/SkeletonEvent.hpp"
</#if>
<#if fields?has_content >
#include "ara/com/SkeletonField.hpp"
</#if>
<#if methods?has_content>
#include "ara/com/SkeletonMethod.hpp"
</#if>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} 
{
</#list>
namespace skeleton {

 <#if events?has_content >
/** <#--EVENTS -->
 * @brief To separate all the events they are encapsulated in a namespace called Events.
 */
namespace events {
     
     <#list events as event>
     using ${event.shortName?cap_first} = ara::com::SkeletonEvent<<@fulltype event.type/>>;
     </#list> 
     
} // namespace events
</#if>

<#if methods?has_content >
/** <#--METHODS -->
 * \brief  To separate all the methods they are encapsulated in a namespace
 * called Methods.
 */
namespace methods {
  <#list methods as method>
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
    <#assign ff = isFireAndForgetMethod(method) />
    <#assign inArgs = getMethodArgs(method, "IN") />
    <#assign argTypes = getArgTypes(inArgs) />
    <#if ff>
using ExecuterClass${method.shortName} = ara::com::SkeletonMethodFireForget<${argTypes?join(", ")}>;
    <#else>
using ExecuterClass${method.shortName} = ara::com::SkeletonMethod<Output${method.shortName}<#if argTypes?has_content>, ${argTypes?join(", ")}</#if>>;
    </#if>
  </#list>
} // namespace methods
</#if>

<#assign numberMethods = methods?size>
<#if fields?has_content >
/** <#--FIELDS -->
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
    <#list fields as field>
     // using ${field.shortName?cap_first} = ara::com::SkeletonField<<@fulltype field.type/>, ${field.hasGetter?c}, ${field.hasSetter?c}, ${field.hasNotifier?c}>;
     <#if field.hasGetter> <#assign numberMethods++> </#if>
     <#if field.hasSetter> <#assign numberMethods++> </#if>
     using ${field.shortName?cap_first} = ara::com::SkeletonField<<@fulltype field.type/>>;
     </#list> 
     
} // namespace fields
</#if>

<#if methods?has_content || fields_has_methods>
<#assign base_class="SkeletonWithMethods<${numberMethods}>">
<#else>
<#assign base_class="Skeleton">
</#if>

class ${name?cap_first}Skeleton : private ::com::service_deployment::${base_class} {
    using BaseClass = ::com::service_deployment::${base_class};
public:
<#assign using_directives = []>
<#if methods?has_content>
  <#list methods as method>
    <#if getMethodArgs(method, "OUT")?has_content>
      <#assign using_directives += ["    using ${method.shortName}Output = Output${method.shortName};"]>
    </#if>
  </#list>
</#if>
<#if using_directives?size != 0>
    /**
     * @brief Typedefs for method outputs.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
${using_directives?join("\n")}
</#if>
    
<#if base_class="SkeletonWithMethods<${numberMethods}>">
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
</#if>
    
    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifier
     *
     * @param instanceID Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00130]}
     */
    <#--- Implicit tested in SkeletonWithAppErrors_CT.cpp SingleDomainReturnValue --->
    ${name?cap_first}Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceSpecifier
     *
     * @param instanceSpec Uniquely identifies what service will be created. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00152]}
     */
    <#--- Implicit tested in Skeleton_CT_general.cpp SOMEIP_SkeletonConstructionInstanceSpecifier, IPC_SkeletonConstructionInstanceSpecifier
          Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
    ${name?cap_first}Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Service Skeleton Ctor.
     *
     * Creates a Service Skeleton with an InstanceIdentifierContainer
     *
     * @param instanceIDs The container holds a list of InstanceIdentifier. 
     *
     * @param mode The method call process mode used in the service, kEvent is used as default. This paramenter is optional. 
     *
     * @ID{[SWS_CM_00153]}
     */
    <#--- Implicit tested in Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
    ${name?cap_first}Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    <#--- Tested in Skeleton_CT_general.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
    ~${name?cap_first}Skeleton() override;
            
    /**
     * @brief Offer the service instance.
     *
     * Offers a service to the applications. Method is idempotent - could be called repeatedly.
     *
     * @return A ComErrc::kFieldValueIsNotValid error is returned if the offered service contains a Field, and the field value is not valid.
     * Additionally, the service shall not be offered.
     *
     * @ID{[SWS_CM_00101]}
     */
    <#--- Tested in Skeleton_CT_general.cpp OfferService --->
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Stops offering a service to the applications. Method is idempotent - could be called repeatedly.
      *
      * @ID{[SWS_CM_00111]}
      */
    <#--- Tested in Skeleton_CT_general.cpp StopOfferService --->
    void StopOfferService();
 
  <#if events?has_content>
    /* Events */
    <#list events as event>
    events::${event.shortName?cap_first} ${event.shortName}{};
    </#list>
  </#if>  

  <#if methods?has_content>
    /**
     * @brief Method functions.
     *
     * A pure virtual method shall be defined inside the specific ServiceSkeleton class for each provided method of the service.
     * The name of this method and its parameters are derived from the signature of the provided service method.
     * The service method input parameters shall become input parameters of the respective method defined inside the ServiceSkeleton class.
     * An Output type combining the possible output parameters shall be provided inside the ServiceSkeleton class.
     *
     * @return The method shall return an ara::core::Future object wrapping the output parameters as result.
     * 
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    <#list methods as method>
      <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
      <#assign ff = isFireAndForgetMethod(method) />
      <#assign inArgs = getMethodArgs(method, "IN") />
      <#if ff>virtual void<#else>virtual ara::core::Future<Output${method.shortName}></#if> ${method.shortName}(<#if inArgs?has_content><#assign isFirstIN=true><#list inArgs as args><#if isFirstIN>const <@fulltype args.type/> ${args.shortName}<#assign isFirstIN=false><#else>,  const <@fulltype args.type/> ${args.shortName}</#if></#list></#if>) = 0;
    </#list>
  </#if>

  <#if fields?has_content>     
    /* Fields */
    <#list fields as field>
    fields::${field.shortName?cap_first} ${field.shortName}{};  
    </#list> 
  </#if>

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    <#--- Implicit tested in Skeleton_CT_InstanceSpecifierConstruction.cpp SOMEIP_SkeletonConstructionInstanceSpecifier --->
    void init();
 
  <#if methods?has_content >
    /* Method executers */
      <#list methods as method>
    <#--- Implicit tested in SkeletonWithAppErrors_CT.cpp SingleDomainReturnValue --->
    methods::ExecuterClass${method.shortName} executerInstance${method.shortName}{};
      </#list>
  </#if>
};

} // namespace skeleton
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
#endif
