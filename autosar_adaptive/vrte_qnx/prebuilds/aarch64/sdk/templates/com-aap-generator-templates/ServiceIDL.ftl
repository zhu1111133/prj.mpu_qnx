<#include "HelperMacros.ftl" ignore_missing=true>
<#----------------------------------------------------------------------------->
<#--  LICENSE HEADER  --------------------------------------------------------->
<#----------------------------------------------------------------------------->
/**
 * \\file  ${name?lower_case}.idl
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */ 
<#----------------------------------------------------------------------------->
<#--  GLOBAL VARIABLE  -------------------------------------------------------->
<#----------------------------------------------------------------------------->

<#--  List of VALUE & STRING - primitive data types + string -->
<#assign listBasic=[]>

<#--  List of un supported types -->
<#assign listUnsupported=[]>

<#-- dummy type for unsupported datatype -->
<#assign dummyDatatype="uint8">

<#-- Unsupported/unknown suffix -->
<#assign unsupportedType="Unsupported">

<#-- suffix for event type -->
<#assign eventTypeSuffix="EventType">


<#----------------------------------------------------------------------------->
<#--  MACROS AND FUNCTIONS  --------------------------------------------------->
<#----------------------------------------------------------------------------->

<#------------------------------------------------------------------------------------->
<#--  Macro: ddsProcessDatatype                                                        -->
<#--    input:  (1) type                                                             -->
<#--            (2) isRootType: true if the type is at the root of Service Interface -->
<#--    output: none                                                                 -->
<#------------------------------------------------------------------------------------->
<#macro ddsProcessDatatype type isRootType>
    <#if type.category?has_content>
        <#switch type.category>
            <#-- category VALUE/String: primitive data types or strings -->
            <#case "VALUE">
            <#case "STRING">
                <@ddsProcessBASIC type isRootType/><#break>
            <#-- not-yet-supported types -->
            <#default><@ddsProcessUNSUPPORTED type isRootType/>
        </#switch>
    </#if>
</#macro>

<#------------------------------------------------------------------------------------->
<#--  Macro: ddsProcessBASIC to process the string data type                      -->
<#--    input:  (1) type                                                             -->
<#--            (2) isRootType: true if the type is at the root of Service Interface -->
<#--    output: none                                                                 -->
<#------------------------------------------------------------------------------------->
<#macro ddsProcessBASIC type isRootType>
    <#if isRootType == true>
        <#if !listBasic?seq_contains(type)>
            <#assign listBasic = listBasic + [type]>
        </#if>
    </#if>
</#macro>

<#------------------------------------------------------------------------------------->
<#--  Macro: ddsProcessUNSUPPORTED                                                   -->
<#--    input:  (1) type: the data type to be processed                              -->
<#--            (2) isRootType: true if the type is at the root of Service Interface -->
<#--    output: none                                                                 -->
<#--    description: This macro processes unsupported data types. If the type is at  -->
<#--                 the root of the Service Interface and is not already in the     -->
<#--                 listUnsupported, it adds the type to the listUnsupported.       -->
<#------------------------------------------------------------------------------------->
<#macro ddsProcessUNSUPPORTED type isRootType>
    <#if isRootType == true>
        <#if !listUnsupported?seq_contains(type)>
            <#assign listUnsupported = listUnsupported + [type]>
        </#if>
    </#if>
</#macro>
<#------------------------------------------------------------------------------------->
<#--  Function: convBasicType_ara2idl                                                       -->
<#--    input:  (1) araType: the ara data type to be converted                         -->
<#--    output: the corresponding idl data type                                        -->
<#--    description: This function maps ara data types to their corresponding idl      -->
<#--                 data types. If the ara type is unrecognized or unsupported,       -->
<#--                 it returns "Unknown".                                             -->
<#------------------------------------------------------------------------------------->
<#function convBasicType_ara2idl araType>
    <#-- Define the mapping between ara data types and idl data types -->
    <#local ret = "">
    <#if araType == "bool">
        <#local ret = "boolean">
    <#elseif araType == "int8_t">
        <#local ret = "int8">
    <#elseif araType == "int16_t">
        <#local ret = "int16">
    <#elseif araType == "int32_t">
        <#local ret = "int32">
    <#elseif araType == "int64_t">
        <#local ret = "int64">
    <#elseif araType == "uint8_t">
        <#local ret = "uint8">
    <#elseif araType == "uint16_t">
        <#local ret = "uint16">
    <#elseif araType == "uint32_t">
        <#local ret = "uint32">
    <#elseif araType == "uint64_t">
        <#local ret = "uint64">
    <#elseif araType == "float">
        <#local ret = "float">
    <#elseif araType == "double">
        <#local ret = "double">
    <#elseif araType == "string">
        <#local ret = "string">
    <#else>
        <#-- Error handling for unrecognized/unsupported types -->
        <#local ret = unsupportedType>
    </#if>
    <#return ret>
</#function>

<#------------------------------------------------------------------------------------->
<#--  Macro: generateIdlType - generate idl code for primitive types and string     -->
<#--    input:  (1) type                                                             -->
<#--            (2) isRootType: true if the type is at the root of Service Interface -->
<#--    output: none                                                                 -->
<#------------------------------------------------------------------------------------->
<#macro generateIdlType type isRootType>
    <#local idlType = convBasicType_ara2idl(type.shortName)>
    <#-- This condition shall be removed once all the data types are supported, keep
         only the first condition -->
    <#if idlType != unsupportedType>
        <#local structName = isRootType?string(idlType + eventTypeSuffix, idlType)>
    <#else>
        <#local idlType = dummyDatatype>
        <#local structName = isRootType?string(type.shortName + eventTypeSuffix, type.shortName) + unsupportedType>
    </#if>
    
    struct ${structName} {
        @key uint16 instance_id;
        ${idlType} data;
    };    
</#macro>

<#----------------------------------------------------------------------------->
<#--  MAIN PROCESSING  -------------------------------------------------------->
<#----------------------------------------------------------------------------->
<#if events?size != 0>
    <#-- modules open bracket -->
    <#assign namespaceCount = 1>    
    <#list namespaceList as namespace>
module ${namespace.symbol?lower_case}_nsl${namespaceCount} {
        <#assign namespaceCount += 1>
    </#list>
module ${name}_nsl${namespaceCount} {
    <#list events as event>
        <@ddsProcessDatatype event.type true/>
    </#list>
    <#--  primitive data types + string  -->
    <#list listBasic as type><@generateIdlType type true/></#list>
    <#list listUnsupported as type><@generateIdlType type true/></#list>

    <#-- modules close bracket -->
}; // ${name}_nsl${namespaceCount}
    <#assign namespaceCount = namespaceCount - 1>
    <#list namespaceList?reverse as namespace>
}; // ${namespace.symbol?lower_case}_nsl${namespaceCount}
        <#assign namespaceCount -= 1>
    </#list>
</#if>
