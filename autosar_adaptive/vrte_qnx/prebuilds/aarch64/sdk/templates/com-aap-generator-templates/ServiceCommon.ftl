<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file  ${name?lower_case}_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */
<#assign namespacesUpper><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespacesUpper}${name?upper_case}_H_INCLUDED
#define ${namespacesUpper}${name?upper_case}_H_INCLUDED

#include ${im.include('"ara/com/types.h"')}
#include ${im.include('"ara/runtime.h"')}
#include ${im.include('"utils/HashFnv1a.hpp"')}
//------------------
<#list im.includes as include>
#include ${include}
</#list> 

<#--- Include all error domains referenced by the methods of the service interface --->
<#assign knownErrorDomains = [] />
<#if methods?has_content>
  <#list methods as method>
    <#assign knownApErrors = getKnownApplicationErrors(method) />
    <#if knownApErrors?has_content>
      <#list knownApErrors as ApError>
        <#if knownErrorDomains?seq_contains(ApError.errorDomain)>
        <#else>
          <#assign knownErrorDomains = knownErrorDomains + [ApError.errorDomain] />
        </#if>
      </#list>
    </#if>
  </#list>
</#if>
<#if knownErrorDomains?has_content>
// Include directories for known error domains
  <#list knownErrorDomains as knownErrorDomain>
    <#-- Construct the namespace path -->
      <#assign errorDomainNamespacePath = "">
      <#list knownErrorDomain.namespaces as namespace>
        <#assign errorDomainNamespacePath = errorDomainNamespacePath + "${namespace.symbol?lower_case}/">
      </#list>
<#--- Tested in ProxyAppError_CT.cpp AppErrorIncludes --->
#include "${errorDomainNamespacePath}${knownErrorDomain.shortName?lower_case}_error_domain.hpp"
  </#list>
</#if>

<#list namespaceList as namespace>
namespace ${im.pushNameSpace(namespace)} {
</#list>

<#if methods?has_content>
/**
 * Definition of output structures for methods.
 */
  <#list methods as method>    
    <#--  SWS_VRTE_TOOLING_METHOD_ARG_DIRECTION_STOP_CON  -->
	  <#assign ff = isFireAndForgetMethod(method) />
	  <#assign outArgs = getMethodArgs(method, "OUT") />   
	  <#if ff == false>
/** Output structure for ${method.shortName}. **/
	  <#if outArgs?has_content == false>
using Output${method.shortName} = void;
	  <#else>
using Output${method.shortName} = struct Output${method.shortName} {
		<#list outArgs as args>
	  ${im.cppTypeName(args.type)} ${args.shortName}{};
    </#list>
	};
	  </#if></#if>
  </#list>
</#if>

class ${name?cap_first}
{
public:
    <#--- Tested in NameSpaces_CT.cpp CheckNamespaceClasses --->
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("${fullInterfaceName}")};
        return identifier;
    }
};

<#list im.openNameSpaces() as symbol>
} // namespace ${symbol}
</#list> 

#endif
