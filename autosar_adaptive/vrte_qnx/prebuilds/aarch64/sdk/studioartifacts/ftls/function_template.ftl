
<#function getSwComponentsCppFun swCompEntity>
<#assign SwComponentsContent="">
<#assign SwComponentsClose="">
<#if swCompEntity?has_content>
 <#list swCompEntity as swcomponententry>
  
  <#if swcomponententry.swComponentPrototype?has_content>
    <#list swcomponententry.swComponentPrototype as comp>
      <#assign SwComponentsContent+="\n">
      <#assign SwComponentsContent+="namespace ${comp.shortName?lower_case}\n">
      <#assign SwComponentsContent+="{\n">
      <#assign SwComponentsClose+="}\n">
    </#list>
   </#if>
      
   <#if swcomponententry.allPorts?has_content>
    <#list swcomponententry.allPorts as port>
     <#assign SwComponentsContent+="ara::core::InstanceSpecifier getInstanceSpecifier_${port.shortName?cap_first}() noexcept(false) {\n">
     <#assign SwComponentsContent+="    constexpr static const char* path{\"${entity.shortName}/${entity.rootSwComponent}/${swcomponententry.swComponentFullPath}${port.shortName}\"};\n">
     <#assign SwComponentsContent+="    const ara::core::StringView pathView{path};\n">
     <#assign SwComponentsContent+="    ara::core::Result<ara::core::InstanceSpecifier> specifier{ara::core::InstanceSpecifier::Create(pathView)};\n">
     <#assign SwComponentsContent+="    assert(specifier.HasValue());\n">
     <#assign SwComponentsContent+="    return specifier.Value();\n">
     <#assign SwComponentsContent+="}\n">
    </#list>
    <#assign SwComponentsContent+=SwComponentsClose>
    <#assign SwComponentsClose="">
   </#if>

 </#list>
</#if>
<#return SwComponentsContent>
</#function>

<#function getSwComponentsHppFun swCompEntity>
<#assign SwComponentsContent="">
<#assign SwComponentsClose="">
<#if swCompEntity?has_content>
 <#list swCompEntity as swcomponententry>
  
  <#if swcomponententry.swComponentPrototype?has_content>
    <#list swcomponententry.swComponentPrototype as comp>
      <#assign SwComponentsContent+="\n">
      <#assign SwComponentsContent+="namespace ${comp.shortName?lower_case}\n">
      <#assign SwComponentsContent+="{\n">
      <#assign SwComponentsClose+="}\n">
    </#list>
   </#if>
      
   <#if swcomponententry.allPorts?has_content>
    <#list swcomponententry.allPorts as port>
     <#assign SwComponentsContent+="/// @brief Returns the InstanceSpecifier pointing to port ${port.shortName}\n">
     <#assign SwComponentsContent+="/// @throws std::bad_alloc in case allocation for the InstanceSpecifier fails\n">
     <#assign SwComponentsContent+="/// @returns The valid InstanceSpecifier\n">
     <#assign SwComponentsContent+="ara::core::InstanceSpecifier getInstanceSpecifier_${port.shortName?cap_first}() noexcept(false);\n">
    </#list>
    <#assign SwComponentsContent+=SwComponentsClose>
    <#assign SwComponentsClose="">
   </#if>
 
 </#list>
</#if>
<#return SwComponentsContent>
</#function>
