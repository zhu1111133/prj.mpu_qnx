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
 * \\file     ${name?lower_case}.cpp
 *
 * \\authors  This file was generated with VRTE typed interface API Generator.
 *
 * \\brief    CPP file for dataelement typed interface.
 *
 */

#include "${name?lower_case}.h"
#include "ara/diag/internal/typed_interface/typed_interface_serializer_util.h"
#include "ara/core/promise.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <cstdint>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list>

${name}::${name}( const ara::core::InstanceSpecifier& instanceSpecifier, ara::diag::ReentrancyType reentrancyType )
   : GenericDataElement( instanceSpecifier, reentrancyType )
{}

<#assign _Whitespace=10>
<#macro inc10WS><#assign _Whitespace=_Whitespace+10></#macro>
<#macro dec10WS><#assign _Whitespace=_Whitespace-10></#macro>
<#assign DEBUG="OFF">
<#-- Process deserializer definition  -->
<#macro ProcessTypeInfo elements>
    <#-- create (de-)serializer lists to avoid deduplication (de-)serializer classes -->
    <#list elements as element>
    <#assign GEN_VALUE_Serializer_list=""><#assign GEN_VALUE_Deserializer_list="">
    <#assign GEN_VECTOR_Serializer_list=""><#assign GEN_VECTOR_Deserializer_list="">
    <#assign GEN_STRUCTURE_Serializer_list=""><#assign GEN_STRUCTURE_Deserializer_list="">
    <#assign GEN_ARRAY_Serializer_list=""><#assign GEN_ARRAY_Deserializer_list="">
    <#assign GEN_STRING_Serializer_list=""><#assign GEN_STRING_Deserializer_list="">
    <#-- set global Variable to "serializer" -->
    <#--<#assign ELEMENT_SHORTNAME=element.shortName>-->
    <#if element.direction == "OUT">
    <#assign TRANSFORMATIONDIRECTION="serializer">
        <@Analyse_Datatype element />
    </#if>
    </#list>
</#macro>
<#macro ProcessOutArg elements>
<#list elements as element>
    <#if element.direction == "OUT">
        <#assign hasOutArg="YES">
    </#if>
</#list>
</#macro>
<#-- Process Future function definition  -->
<#macro ProcessFutureFnDefinition FnName didFn ReturnType>
<#assign hasInArg = "NO">
<#if FnName == "Read">
// RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
<@TYPE_araCoreFuture/><${ReturnType}> ${name}::${FnName}GenericDataElement(
    <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler )
{
    auto dataElement${FnName}OutputFuture = ${FnName}( metaInfo, std::move( cancellationHandler ) );
    return dataElement${FnName}OutputFuture.then( ${name}::onDataElement${FnName}OperationOutputFutureReady );
}
</#if>
</#macro>
<#macro ProcessOnDataElementOperationOutputFutureReady FnName didFn ReturnType FutureType>
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
<@TYPE_araCoreResult/><${ReturnType}> ${name}::onDataElement${FnName}OperationOutputFutureReady( <@FutureParameter FnName FutureType/> )
{
   <#if FnName == "Read">
   using ResultType = <@TYPE_araCoreResult/><${ReturnType}>;

   <@TYPE_araDiagGenericDataElementOperationOutput/> operation_output;
   </#if>
   const <@TYPE_araCoreResult/><${FutureType}, <@TYPE_araCoreErrorCode/>> dataElement${FnName}OperationResult = dataElement${FnName}OutputFuture.GetResult( );
   if ( dataElement${FnName}OperationResult ) {
      <#assign hasOutArg = "NO">
      <#if didFn.arguments?has_content>
          <@ProcessOutArg didFn.arguments/>
      </#if>
      <#if hasOutArg == "YES">
      // calculate generic output size
      </#if>
      <#assign GEN_VALUE_Serializer_list_names_collective="">
      <#if didFn.arguments?has_content>
      <#assign targetBufferCalc="No">
      <@ProcessTypeInfo didFn.arguments/>
      <#if FnName == "Read">
      operation_output.responseData.resize( generic_output_size );
      </#if>
      <#if GEN_VALUE_Serializer_list_names_collective != "">
      uint8_t* target_buffer = &operation_output.responseData[ 0U ];
      </#if>
      <#assign targetBufferCalc="Yes">
      <@ProcessTypeInfo didFn.arguments/>
      </#if>
      <#if FnName == "Read">
      return ResultType::FromValue( operation_output );
      </#if>
   } else {
      return ResultType::FromError( dataElement${FnName}OperationResult.Error( ) );
   }
}

</#macro>
<#macro FutureParameter FnName FutureType><@TYPE_araCoreFuture/><${FutureType}> dataElement${FnName}OutputFuture</#macro>
<#if read?has_content>
    <#assign FnName = "Read">
    <#assign FutureType = "Output">
    <#assign ReturnType><@TYPE_araDiagGenericDataElementOperationOutput/></#assign>
    <@ProcessFutureFnDefinition FnName read ReturnType/>
    <@ProcessOnDataElementOperationOutputFutureReady FnName read ReturnType FutureType/>
</#if>
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>
<#----------------------------------------------------------------------------------------------------------------------------------------------
--  codegen_VALUEfunction
----------------------------------------------------------------------------------------------------------------------------------------------->
<#macro codegen_VALUEfunction VALUE_type VALUE_type_name isTypeReference><#if DEBUG!="ONLY">
<#if TRANSFORMATIONDIRECTION=="serializer">
    <#if !(GEN_VALUE_Serializer_list_names_collective?contains(" ${SHORTNAME},"))>
    <#assign GEN_VALUE_Serializer_list_names_collective=GEN_VALUE_Serializer_list_names_collective + " ${SHORTNAME},">
    </#if>
    <#if !(GEN_VALUE_Serializer_list?contains(";${VALUE_type}"))>
    <#assign GEN_VALUE_Serializer_list=GEN_VALUE_Serializer_list + ";${VALUE_type}">
    <#if targetBufferCalc == "No">
     size_t generic_output_size = ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize( &dataElement${FnName}OperationResult->${SHORTNAME} );
    <#elseif targetBufferCalc=="Yes">
      if ( !ara::diag::internal::typed_interface::SerializerUtil::serialize( target_buffer, generic_output_size, &dataElement${FnName}OperationResult->${SHORTNAME} ) ) {
          return ResultType::FromError( <@TYPE_araDiagDiagUdsNrcErrcKGeneralReject/> );
      }
      generic_output_size -= ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize( &dataElement${FnName}OperationResult->${SHORTNAME} );
      target_buffer += ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize( &dataElement${FnName}OperationResult->${SHORTNAME} );
    </#if>
    </#if>
</#if></#if></#macro>
