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
<#if methods?has_content>
#include ${im.include('"ara/com/exceptions.hpp"')}
</#if>
//------------------
<#list im.includes as include>
#include ${include}
</#list> 


<#assign knownApErrors = ["no error"] />

<#if methods?has_content>
  <#list methods as method>
  <#list method.possibleApErrors as possibleApError>
   /**
   * Definition of application error ${possibleApError.shortName}
   */
  <#if !(knownApErrors?seq_contains("${possibleApError.shortName}"))>
    <#assign knownApErrors = knownApErrors + [ "${possibleApError.shortName}" ] />
    class ${possibleApError.shortName} : public ara::com::ApplicationErrorException {
    public:
        ${possibleApError.shortName}() :
            ara::com::ApplicationErrorException()
            {} 

            ${possibleApError.shortName}( std::string errorInfo ) :
                ara::com::ApplicationErrorException(),
                m_errorInfo(std::move(errorInfo))
            {

            }

		const std::string& get_${possibleApError.shortName}Info() const { return m_errorInfo; }

		const char *what() const noexcept final override { return errorMessage_; }

    private:
      std::uint8_t errorCode_ = ${possibleApError.errorCode};
      static constexpr const char* errorMessage_ = "DemoApplicationError ErrorCode: ${possibleApError.errorCode}";
      std::string m_errorInfo;

    };

  </#if>
  </#list> 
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
    <#assign x=method.arguments?size>
    <#assign m_out=0>
    <#assign m_inout=0>
      <#list 0..x as i>
        <#if method.arguments[i]?has_content>
          <#if method.arguments[i].direction =="OUT">
            <#assign m_out=1>
          </#if>
          <#if method.arguments[i].direction =="INOUT">
            <#stop "UNSUPPORTED CONFIGURATION in ${method.shortName} - Currently INOUT arguments are not supported, only methods with at least one input AND at least one output argument are supported.">
          </#if>
        </#if>
      </#list>
      <#if m_out==1>
  /** Output structure for ${method.shortName}. **/
  using Output${method.shortName} = struct Output${method.shortName} {
        <#list 0..x as i>
          <#if method.arguments[i]?has_content>
            <#if method.arguments[i].direction == "OUT">
      ${im.cppTypeName(method.arguments[i].type)} ${method.arguments[i].shortName};        
            </#if>
          </#if>
        </#list>
  };
      <#else>
  /** ${method.shortName} is a fire-and-forget method. **/
      </#if>
  </#list>
</#if>

class ${name?cap_first}
{
public:
    static uint64_t GetServiceIdentifier()
    {
        <#assign namespaces><#list namespaceList as namespace>${namespace.symbol?lower_case}/</#list></#assign>
        uint64_t identifier = <#if serviceId != "0x0">${serviceId}U<#else>::com::utils::HashFnv1a64("${namespaces}${name?cap_first}")</#if>;
        return identifier;
    }

    static const ara::com::ServiceIdentifier& GetServiceVersion()
    {
        static const ara::com::ServiceVersion version = "${serviceVersion}";
        return version;
    }        

    static uint8_t GetMajorVersion()
    {
        <#if serviceId != "0x0">
        uint8_t major = ${serviceVersion?split(".")[0]};
        <#else>
        uint8_t major = 1;
        </#if>
        return major;
    }

    static uint32_t GetMinorVersion()
    {
        <#if serviceId != "0x0">
        uint32_t minor = ${serviceVersion?split(".")[1]};
        <#else>
        uint32_t minor = 0;
        </#if>
        return minor;
    }

    <#-- TODO IsSerialized() is to be reading the EcuCfg -->
    static bool IsSerialized() {return <#if serializer??>true<#else>false</#if>;}
};

<#list im.openNameSpaces() as symbol>
} // namespace ${symbol}
</#list> 

#endif
