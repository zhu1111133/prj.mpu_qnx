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
 * \\brief    CPP file for routine typed interface.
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

${name}::${name}(const ara::core::InstanceSpecifier& instanceSpecifier)
   : GenericRoutine(instanceSpecifier)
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
    <#if element.direction == "IN">
    <#assign TRANSFORMATIONDIRECTION="deserializer">
        <@Analyse_Datatype element /> <#-- //sub-Makros benutzen die Variable TRANSFORMATIONDIRECTION -->
    <#elseif element.direction == "OUT">
    <#assign TRANSFORMATIONDIRECTION="serializer">
        <@Analyse_Datatype element />
    </#if>
    </#list>
</#macro>
<#macro ProcessInArg elements>
<#list elements as element>
    <#if element.direction == "IN">
        <#assign hasInArg="YES">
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
<#macro ProcessFutureFnDefinition FnName routineFn>
<#assign hasInArg = "NO">
<#if routineFn.arguments?has_content>
    <@ProcessInArg routineFn.arguments/>
</#if>
<#if FnName != "RequestResult">
// RULECHECKER_comment(4, 1, check_parameter_name_match, "see PWI #27098", false);
// RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(1, 1, check_max_parameters, "defined by AUTOSAR, analyzed with PWI #35605", true);
<@TYPE_araCoreFuture/><<@TYPE_araDiagGenericRoutineOperationOutput/>> ${name}::${FnName}( <@TYPE_stdUint16_t/>, <@TYPE_araCoreSpan/><const <@TYPE_stdUint8_t/>><#if hasInArg == "YES"> requestData</#if>, <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler )
<#else>
// RULECHECKER_comment(4, 1, check_parameter_name_match, "see PWI #27098", false);
// RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(1, 1, check_max_parameters, "defined by AUTOSAR, analyzed with PWI #35605", true);
<@TYPE_araCoreFuture/><<@TYPE_araDiagGenericRoutineOperationOutput/>> ${name}::${FnName}s( <@TYPE_stdUint16_t/>, <@TYPE_araCoreSpan/><const <@TYPE_stdUint8_t/>><#if hasInArg == "YES"> requestData</#if>, <@TYPE_araDiagMetaInfo/> metaInfo, <@TYPE_araDiagCancellationHandler/> cancellationHandler )
</#if>
{
   <#if hasInArg == "YES">
   size_t offset    = 0U;
   size_t readBytes = 0U;
   auto serviceResponsePromise = <@TYPE_araCorePromise/><<@TYPE_araDiagGenericRoutineOperationOutput/>>();
   </#if>
   <#if routineFn.arguments?has_content>
   <#assign GEN_VALUE_Deserializer_list_names_collective="">
   <#assign GEN_VALUE_Serializer_list_names_collective="">
   <#assign targetBufferCalc="">
   <@ProcessTypeInfo routineFn.arguments/>
    <#-- arguments are declared in fn -->
   <#if FnName != "RequestResult">
   auto routineControl${FnName}OutputFuture = ${FnName}(${GEN_VALUE_Deserializer_list_names_collective} metaInfo, std::move(cancellationHandler));
   <#else>
   auto routineControl${FnName}OutputFuture = ${FnName}s(${GEN_VALUE_Deserializer_list_names_collective} metaInfo, std::move(cancellationHandler));
   </#if>
   <#else>
   <#--no(empty) arguments are declared in fn -->
   <#if FnName != "RequestResult">
   auto routineControl${FnName}OutputFuture = ${FnName}( metaInfo, std::move(cancellationHandler));
   <#else>
   auto routineControl${FnName}OutputFuture = ${FnName}s( metaInfo, std::move(cancellationHandler));
   </#if>
   </#if>
   return routineControl${FnName}OutputFuture.then( &${name}::onRoutineControl${FnName}OperationOutputFutureReady );
}

</#macro>
<#macro ProcessOnRoutineControlOperationOutputFutureReady FnName routineFn>
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
<@TYPE_araCoreResult/><<@TYPE_araDiagGenericRoutineOperationOutput/>> ${name}::onRoutineControl${FnName}OperationOutputFutureReady(<@FutureParameter FnName/>)
{
   <@TYPE_araDiagGenericRoutineOperationOutput/> operation_output;
   const <@TYPE_araCoreResult/><${FnName}Output> routineControl${FnName}OperationResult = routineControl${FnName}OutputFuture.GetResult( );
   if (routineControl${FnName}OperationResult) {
      <#assign hasOutArg = "NO">
      <#if routineFn.arguments?has_content>
          <@ProcessOutArg routineFn.arguments/>
      </#if>
      <#if hasOutArg == "YES">
      // calculate generic output size
      size_t generic_output_size = 0U;
      </#if>
      <#assign GEN_VALUE_Serializer_list_names_collective="">
      <#if routineFn.arguments?has_content>
      <#assign targetBufferCalc="No">
      <@ProcessTypeInfo routineFn.arguments/>
      operation_output.responseData.resize( generic_output_size );
      <#if GEN_VALUE_Serializer_list_names_collective != "">
      uint8_t* target_buffer = &operation_output.responseData[ 0U ];
      </#if>
      <#assign targetBufferCalc="Yes">
      <@ProcessTypeInfo routineFn.arguments/>
      </#if>
      return ara::core::Result<ara::diag::GenericRoutine::OperationOutput>::FromValue(operation_output);
   } else {
      return ara::core::Result<ara::diag::GenericRoutine::OperationOutput>::FromError(routineControl${FnName}OperationResult.Error());
   }
}

</#macro>
<#macro FutureParameter FnName><@TYPE_araCoreFuture/><${FnName}Output> routineControl${FnName}OutputFuture</#macro>
<#if start?has_content>
    <#assign FnName = "Start">
    <@ProcessFutureFnDefinition FnName start/>
    <@ProcessOnRoutineControlOperationOutputFutureReady FnName start/>
</#if>
<#if stop?has_content>
    <#assign FnName = "Stop">
    <@ProcessFutureFnDefinition FnName stop/>
    <@ProcessOnRoutineControlOperationOutputFutureReady FnName stop/>
</#if>
<#if requestResult?has_content>
    <#assign FnName = "RequestResults">
    <@ProcessFutureFnDefinition FnName requestResult/>
    <@ProcessOnRoutineControlOperationOutputFutureReady FnName requestResult/>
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
      generic_output_size += ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize(&routineControl${FnName}OperationResult->${SHORTNAME});
    <#elseif targetBufferCalc=="Yes">
      if (!ara::diag::internal::typed_interface::SerializerUtil::serialize(target_buffer, generic_output_size, &routineControl${FnName}OperationResult->${SHORTNAME})) {
         return ara::core::Result<ara::diag::GenericRoutine::OperationOutput>::FromError(<@TYPE_araDiagDiagUdsNrcErrcKIncorrectMsgLength/>);
      }
      generic_output_size -= ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize(&routineControl${FnName}OperationResult->${SHORTNAME});
      target_buffer += ara::diag::internal::typed_interface::SerializerUtil::computeSerializedSize( &routineControl${FnName}OperationResult->${SHORTNAME});
    </#if>
    </#if>
<#elseif TRANSFORMATIONDIRECTION="deserializer">
   <#if !(GEN_VALUE_Deserializer_list_names_collective?contains(" ${SHORTNAME},"))>
   <#assign GEN_VALUE_Deserializer_list_names_collective=GEN_VALUE_Deserializer_list_names_collective + " ${SHORTNAME},">
   <#if !(GEN_VALUE_Deserializer_list?contains(";${VALUE_type}"))>
   <#assign GEN_VALUE_Deserializer_list=GEN_VALUE_Deserializer_list + ";${VALUE_type}">
   <#if VALUE_type == "double" || VALUE_type == "float"|| VALUE_type == "bool">
   ${VALUE_type} ${SHORTNAME};
   <#elseif isTypeReference =="YES">
   ${VALUE_type_name} ${SHORTNAME};
   <#else>
   std::${VALUE_type} ${SHORTNAME};
   </#if>
   if (!ara::diag::internal::typed_interface::SerializerUtil::deserialize( requestData.subspan(offset), &${SHORTNAME}, &readBytes)) {
      serviceResponsePromise.SetError( <@TYPE_araDiagDiagUdsNrcErrcKIncorrectMsgLength/>);
      return serviceResponsePromise.get_future();
   }
   offset += readBytes;
   </#if>
</#if>
</#if></#if></#macro>
