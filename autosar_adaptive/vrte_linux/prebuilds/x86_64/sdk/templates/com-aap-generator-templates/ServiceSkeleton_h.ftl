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
  <#assign x=255>
  <#list methods as method>
    <#assign m_out=0>
    <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction =="OUT"><#assign m_out=1><#break></#if></#if></#list>
     using ExecuterClass${method.shortName} = ara::com::SkeletonMethod<#if m_out==1><Output${method.shortName}<#else>FireForget<</#if><#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN"><#if m_out==1>,</#if>${im.cppTypeName(method.arguments[i].type)}<#assign m_out=1></#if></#if></#list>>;
  </#list> 
} // namespace methods
</#if>


<#if fields?has_content >
/** <#--FIELDS -->
 * \brief  To separate all the fields they are encapsulated in a namespace
 * called Fields.
 */
namespace fields {
    
    <#list fields as field>
     // using ${field.shortName?cap_first} = ara::com::SkeletonField<<@fulltype field.type/>, ${field.hasGetter?c}, ${field.hasSetter?c}, ${field.hasNotifier?c}>;
     using ${field.shortName?cap_first} = ara::com::SkeletonField<<@fulltype field.type/>>;
     </#list> 
     
} // namespace fields
</#if>

<#if methods?has_content || fields_has_methods>
<#assign base_class="SkeletonWithMethods">
<#else>
<#assign base_class="Skeleton">
</#if>

class ${name?cap_first}Skeleton : private ::com::service_deployment::${base_class} {
    using BaseClass = ::com::service_deployment::${base_class};
public:
<#assign using_directives = []>
<#if methods?has_content>
  <#list methods as method>
    <#assign x=method.arguments?size>
      <#assign out=0>
      <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "OUT"><#assign out=1></#if></#if></#list>
    <#if out == 1>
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
    
<#if base_class="SkeletonWithMethods">
    /** @brief Default error handler with no functionality. */
    using BaseClass::E2EErrorHandler;

    /** @brief Process the next method call. */
    using BaseClass::ProcessNextMethodCall;
</#if>
    
    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    ${name?cap_first}Skeleton(const ara::com::InstanceIdentifier& instanceID, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance specifier as parameter.
     */
    ${name?cap_first}Skeleton(const ara::core::InstanceSpecifier &instanceSpec, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Ctor taking instance ID container as parameter.
     */
    ${name?cap_first}Skeleton(const ara::com::InstanceIdentifierContainer &instanceIDs, ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent);

    /**
     * @brief Destructor.
     */
    ~${name?cap_first}Skeleton();
            
    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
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
     * @remark
     * @ID{[SWS_CM_00191]}
     */
    <#list methods as method>
      <#assign x=255>
        <#assign out=0>
        <#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "OUT"><#assign out=1></#if></#if></#list>
        <#assign ii=0> <#--local counter for numbering input parameters-->
      <#if out == 1>virtual ara::core::Future<Output${method.shortName}> <#else>virtual void </#if>${method.shortName}(<#list 0..x as i><#if method.arguments[i]?has_content><#if method.arguments[i].direction == "IN"><#if ii != 0>, </#if>const <@fulltype method.arguments[i].type/> input${ii}<#assign ii=ii+1></#if></#if></#list><#if ii == 0>void</#if>) = 0;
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
    void init();
 
  <#if methods?has_content >
    /* Method executers */
      <#list methods as method>
    methods::ExecuterClass${method.shortName} executerInstance${method.shortName}{};
      </#list>
  </#if>
};

} // namespace skeleton
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list> 
#endif
