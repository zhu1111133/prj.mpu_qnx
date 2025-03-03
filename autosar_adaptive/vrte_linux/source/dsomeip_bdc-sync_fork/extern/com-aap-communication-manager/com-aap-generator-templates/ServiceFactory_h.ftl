<#--  <#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_SERVICE_FACTORY_INCLUDED
#define ${namespaces}${name?upper_case}_SERVICE_FACTORY_INCLUDED  -->

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list> 

class ${name?cap_first}InstanceSpecMapping {
public:

    ${name?cap_first}InstanceSpecMapping();

    static void Init();
};

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>

<#--  #endif  -->
