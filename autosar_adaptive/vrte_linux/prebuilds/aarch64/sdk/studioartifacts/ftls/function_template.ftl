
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
     <#assign SwComponentsContent+="ara::core::StringView        ${port.shortName?lower_case}InstancePath(\"${entity.shortName}/${entity.rootSwComponent}/${swcomponententry.swComponentFullPath}${port.shortName}\");\n">
     <#assign SwComponentsContent+="ara::core::InstanceSpecifier ${port.shortName?lower_case}Instance = ara::core::InstanceSpecifier::Create(${port.shortName?lower_case}InstancePath).Value();\n">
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
     <#assign SwComponentsContent+="extern ara::core::InstanceSpecifier ${port.shortName?lower_case}Instance;\n">
    </#list>
    <#assign SwComponentsContent+=SwComponentsClose>
    <#assign SwComponentsClose="">
   </#if>
 
 </#list>
</#if>
<#return SwComponentsContent>
</#function>
