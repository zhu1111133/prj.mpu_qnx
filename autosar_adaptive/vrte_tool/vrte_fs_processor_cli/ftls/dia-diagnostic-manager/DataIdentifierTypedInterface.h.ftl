<#include "HelperMacros.ftl" ignore_missing=true>
/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/**
 * \\file     ${name?lower_case}.h
 *
 * \\authors  This file was generated with VRTE typed interface API Generator.
 *
 * \\brief    Header file for dataidentifier typed interface.
 *
 */

#ifndef ${name?upper_case}_H
#define ${name?upper_case}_H

#include "ara/core/promise.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/generic_data_identifier.h"
#include "ara/diag/meta_info.h"
#include "ara/diag/reentrancy.h"
<#list im.includes as include>
#include ${include}
</#list>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list>
<#assign _Whitespace=10>
<#macro inc10WS><#assign _Whitespace=_Whitespace+10></#macro>
<#macro dec10WS><#assign _Whitespace=_Whitespace-10></#macro>
<#assign DEBUG="OFF">

<#----------------------------------------------------------------------------------------------------------------------------------------------
--  ProcessStruct
--
--     generic function to process all element types (start, stop and requestResults)
--
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro ProcessStruct elements>
    <#list elements as element>
    <#-- create (de-)serializer lists to avoid deduplication (de-)serializer classes -->
    <#assign GEN_VALUE_Serializer_list=""><#assign GEN_VALUE_Deserializer_list="">
    <#assign GEN_VECTOR_Serializer_list=""><#assign GEN_VECTOR_Deserializer_list="">
    <#assign GEN_STRUCTURE_Serializer_list=""><#assign GEN_STRUCTURE_Deserializer_list="">
    <#assign GEN_ARRAY_Serializer_list=""><#assign GEN_ARRAY_Deserializer_list="">
    <#assign GEN_STRING_Serializer_list=""><#assign GEN_STRING_Deserializer_list="">
    <#-- set global Variable to "serializer" -->
    <#if element.direction == "OUT">
    <#assign TRANSFORMATIONDIRECTION="serializer">
        <@Analyse_Datatype element /> <#-- //sub-Makros benutzen die Variable TRANSFORMATIONDIRECTION -->
    </#if>
    </#list>
</#macro>

<#macro ProcessVirtualPublicFnDeclaration elements>
    <@compress single_line=true>
    <#list elements as element>
    <#-- create (de-)serializer lists to avoid deduplication (de-)serializer classes -->
    <#assign GEN_VALUE_Serializer_list=""><#assign GEN_VALUE_Deserializer_list="">
    <#assign GEN_VECTOR_Serializer_list=""><#assign GEN_VECTOR_Deserializer_list="">
    <#assign GEN_STRUCTURE_Serializer_list=""><#assign GEN_STRUCTURE_Deserializer_list="">
    <#assign GEN_ARRAY_Serializer_list=""><#assign GEN_ARRAY_Deserializer_list="">
    <#assign GEN_STRING_Serializer_list=""><#assign GEN_STRING_Deserializer_list="">
    <#-- set global Variable to "serializer" -->
    <#if element.direction == "IN">
    <#assign TRANSFORMATIONDIRECTION="deserializer">
        <@Analyse_Datatype element /> <#-- //sub-Makros benutzen die Variable TRANSFORMATIONDIRECTION -->
    </#if>
    </#list>
    </@compress>
</#macro>

<#macro generateHeaderClass>

class ${name} : public <@TYPE_araDiagGenericDataIdentifier/> {
public:
    <#if read?has_content>
    // RULECHECKER_comment(1, 1, check_non_pod_struct, "defined by AUTOSAR, analyzed with PWI #35605", true);
    struct Output {
    <#if read.arguments?has_content>
	// RULECHECKER_comment(1, 30, check_non_private_non_pod_field, "defined by AUTOSAR, analyzed with PWI #35605", true);
    <@ProcessStruct read.arguments/>
    </#if>
    };
    </#if>

    explicit ${name}(const ara::core::InstanceSpecifier& instanceSpecifier,ara::diag::DataIdentifierReentrancyType reentrancyType = {ara::diag::ReentrancyType::kNot,ara::diag::ReentrancyType::kNot,ara::diag::ReentrancyType::kNot});

    ~${name}( ) override
    {
    }

    ${name}( ) = delete;

    ${name}( const ${name}& ) = delete;

    ${name}( ${name}&& ) = delete;

    ${name}& operator=( const ${name}& ) = delete;

    ${name}& operator=( ${name}&& ) = delete;

    <#if read?has_content>
    // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
    virtual <@TYPE_araCoreFuture/><Output> Read(<#if read.arguments?has_content><@ProcessVirtualPublicFnDeclaration read.arguments/></#if> <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler) = 0;
    </#if>

    <#if write?has_content>
    // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
    virtual <@TYPE_araCoreFuture/><void> Write(<#if write.arguments?has_content><@ProcessVirtualPublicFnDeclaration write.arguments/></#if> <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler) = 0;
    </#if>

private:
    <#if read?has_content>
    <#assign FnName = "Read">
    <#assign ReturnType><@TYPE_araDiagGenericDataIdentifierOperationOutput/></#assign>
    <@ProcessVirtualPrivateFnDeclaration FnName ReturnType/>
    </#if>

    <#if write?has_content>
    <#assign FnName = "Write">
    <#assign ReturnType = "void">
    <@ProcessVirtualPrivateFnDeclaration FnName ReturnType/>
    </#if>

    <#if read?has_content>
    <#assign FnName = "Read">
    <#assign FutureType = "Output">
    <#assign ReturnType = "ara::diag::GenericDataIdentifier::OperationOutput">
    <@RoutineCtrlFutureVarDeclaration FnName ReturnType FutureType/>
    </#if>
};
</#macro>

<#macro RoutineCtrlFutureVarDeclaration FnName ReturnType FutureType>
    // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
    static <@TYPE_araCoreResult/><${ReturnType}> onDataIdentifier${FnName}OperationOutputFutureReady(<@FutureParameter FnName FutureType/>);
</#macro>

<#macro FutureParameter FnName FutureType><@TYPE_araCoreFuture/><${FutureType}> dataIdentifier${FnName}OutputFuture</#macro>

<#macro ProcessVirtualPrivateFnDeclaration FnName ReturnType>
 <#if FnName == "Read">
    // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
    <@TYPE_araCoreFuture/><${ReturnType}> ${FnName}( <@TYPE_stdUint16_t/> dataIdentifier, <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler ) override;
 <#else>
    // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
    // RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
    <@TYPE_araCoreFuture/><${ReturnType}> ${FnName}( <@TYPE_stdUint16_t/> dataIdentifier, <@TYPE_araCoreSpan/><const <@TYPE_stdUint8_t/>> requestData, <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler ) override;
 </#if>
</#macro>
<#----------------------------------------------------------------------------------------------------------------------------------------------
--  codegen_VALUEfunction
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_VALUEfunction VALUE_type VALUE_type_name isTypeReference><#if DEBUG!="ONLY">
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VALUE_Serializer_list?contains(";${VALUE_type}"))>
    <#assign GEN_VALUE_Serializer_list=GEN_VALUE_Serializer_list + ";${VALUE_type}">
    <#---//VALUE of type ${VALUE_type_name} with value type ${VALUE_type} <#if SHORTNAME != "">and Shortname ${SHORTNAME}</#if> ---->
    <#if isTypeReference =="YES">
        ${VALUE_type_name} ${SHORTNAME};
    <#else>
${VALUE_type} ${SHORTNAME};
</#if>
    </#if>
<#elseif TRANSFORMATIONDIRECTION="deserializer">
     <#if !(GEN_VALUE_Deserializer_list?contains(";${VALUE_type}"))>
     <#assign GEN_VALUE_Deserializer_list=GEN_VALUE_Deserializer_list + ";${VALUE_type}">
      <#if VALUE_type == "double" || VALUE_type == "float" || VALUE_type == "bool">
         ${VALUE_type} ${SHORTNAME},
      <#elseif isTypeReference =="YES">
         ${VALUE_type_name} ${SHORTNAME},
      <#else>
         std::${VALUE_type} ${SHORTNAME},
      </#if>
     </#if>
</#if></#if></#macro>
<#if name?has_content>
<@generateHeaderClass/>
</#if>

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>

#endif
