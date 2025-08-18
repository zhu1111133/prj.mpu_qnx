<#include "HelperMacros.ftl" ignore_missing=true>
${licenseHeader}
/**
 * \\file  ${name?lower_case}_s2sserializer.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for ${name}
 *
 */ 
<#function getInstanceIDs>
    <#assign allInstanceIds = []/>
    <#if (someipInstances)?has_content>
        <#list someipInstances as instance>
            <#if (instance.serviceInstanceId)?has_content>
                <#if !(allInstanceIds?seq_contains("${instance.serviceInstanceId}"))>
                    <#assign allInstanceIds = allInstanceIds + [ "${instance.serviceInstanceId}" ] />
                </#if>
            </#if>
            <#if (instance.requiredServiceInstanceId)?has_content>
                <#assign requiredInstanceId = getRequiredServiceInstanceId(instance) />
                <#if !(allInstanceIds?seq_contains("${requiredInstanceId}"))>
                    <#assign allInstanceIds = allInstanceIds + [ "${requiredInstanceId}" ] />
                </#if>
            </#if>
        </#list>
    </#if>
    <#return allInstanceIds>
</#function>
<#function getEventConfiguration s2s_eventMappings instance_id event_id>
    <#list s2s_eventMappings as entry>
        <#if entry.instance_id == instance_id && entry.event_id == event_id>
            <#return entry.i_signal_names>
        </#if>
    </#list>
    
    <#return []>
</#function>
<#function getSignalName associatedMember signalNames>
    <#list signalNames as entry>
        <#if entry.eventAssociatedMember == associatedMember>
            <#return entry.name>
        </#if>
    </#list>
    <#return []>
</#function>

<#-- Generated COM c++ serialialization / deserialization classes based on ftl mappings -->

<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_S2S_SERIALIZER_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_S2S_SERIALIZER_HPP_INCLUDED

#include "ara/com/types.h"
#include "s2s/s2s_type_convert.hpp"
#include "serializer/IS2SSerializer.hpp"
#include "serializer/IS2SDeserializer.hpp"

<#list im.includes as include>
#include ${include}
</#list>

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list>

<#if serviceId != "0x0">
    <@generateS2SMappings />
    <#assign allInstanceIds = getInstanceIDs()/>
    <#list sipevents as sipevent>
        <#assign generatedIds = []>
        <#list allInstanceIds as instance_id>
            <#assign signalNames = getEventConfiguration(s2s_eventMappings, instance_id, sipevent.eventId)>
            <#if signalNames?has_content>
                <#assign direction="serialize">
                <@GenerateS2SSerializeClass sipevent.event instance_id signalNames/>
                    
                <#assign direction="deserialize">
                <@GenerateS2SDeserializeClass sipevent.event instance_id signalNames/>
                    
                <#assign generatedIds = generatedIds + [instance_id]>
                    
            </#if>
        </#list>
        <@GenerateDummySerializers sipevent.event/>
        <@GenerateEventGetters sipevent.event generatedIds/>
    </#list>
<#else>
    <#list events as event>
        <#assign generatedIds = []>
        <@GenerateDummySerializers event/>
        <@GenerateEventGetters event generatedIds/>
    </#list>
</#if>

<#macro AnalizeDataType type signalNames object associatedMember="">
    <#switch type.category>
        <#case "VALUE"><@ProcessVALUE type signalNames object associatedMember/><#break>
        <#case "STRUCTURE"><@ProcessSTRUCTURE type signalNames object associatedMember/><#break>
        <#case "ARRAY"><@ProcessARRAY type signalNames object associatedMember/><#break>
        <#case "TYPE_REFERENCE"><@ProcessTYPE_REFERENCE type signalNames object associatedMember/><#break>
        <#-- S2S (Classic AUTOSAR) does not support variable sized data such as strings. Therefore, the default case cannot be reached. -->
    </#switch>
</#macro>

<#macro ProcessVALUE type signalNames object associatedMember>
    <#local signalName=getSignalName(associatedMember, signalNames)>
    <#if signalName?has_content>
        if(iSignalHash == ${util.fnv1a32(signalName)}UL)
        {
            if(iSignalLength > (sizeof(<@fulltype type/>) * 8U))
            {
                return false;
            }
        <#if direction == "serialize">
            // The following reinterpret_cast is used to convert a pointer to a specific object type to a pointer to uint8_t (byte).
            // This is necessary for serialization purposes, where we need to treat the entire object as a contiguous block of memory.
            // By casting to uint8_t*, we can access the raw bytes of the object and copy them into a byte buffer for transmission or storage.
            // This cast is well-defined in this context because we are simply reinterpreting the memory representation of the object, without modifying the actual data or violating any alignment requirements.
            /* RULECHECKER_comment(2, 1, check_reinterpret_cast, "The following reinterpret-cast is well defined for accessing raw bytes of the object for serialization.", true) */
            /* RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "The following reinterpret-cast is well defined for accessing raw bytes of the object for serialization.", true) */
            pdata = reinterpret_cast<const std::uint8_t*>(${object});
            // coverity[autosar_cpp14_m5_0_15_violation] The pointer is arithmetic happens here in order to facilitate the usage of std::copy, which manages the source and the destination memory areas.
            std::copy(pdata, pdata + sizeof(<@fulltype type/>), std::back_inserter(iSignalOutBuffer));
        <#else>
            *${object} = ::com::s2s::convert<<@fulltype type/>>(iSignalInBuffer, iSignalLength);
        </#if>
            return true;
        }
    </#if>
</#macro>

<#macro ProcessTYPE_REFERENCE type signalNames object associatedMember>
    <#--  SWS_VRTE_TOOLING_ENUM_STOP_CON  -->
    <#lt><@ProcessVALUE type signalNames object associatedMember/>
</#macro>

<#macro ProcessSTRUCTURE type signalNames object associatedMember>
    <#list type.subElements as subElement>
        <@AnalizeDataType subElement.typeReference.typeReference signalNames "(&(${object}->${subElement.shortName}))" "${associatedMember}.${subElement.shortName}"/>
    </#list>
</#macro>

<#macro ProcessARRAY type signalNames object associatedMember>
    <#local signalName=getSignalName(associatedMember, signalNames)>
    <#list type.templateArguments as templateArgument>
            <#local category=templateArgument.templateType.category>
            <#local templatetypeName=templateArgument.templateType.shortName>
            <#local templatetype=templateArgument.templateType>
    </#list>
    <#local isEnum = false>
    <#if !(category == "VALUE")>
        <#--  SWS_VRTE_TOOLING_ENUM_STOP_CON  -->
        <#--  SWS_VRTE_TOOLING_ARRAY_STOP_CON  -->
        <#local isEnum = true>
    </#if>
    <#if signalName?has_content>
        if(iSignalHash == ${util.fnv1a32(signalName)}UL)
        {
            if(iSignalLength > (${object}->size() * 8U))
            {
                return false;
            }
        <#if direction == "serialize">
            <#if isEnum == false>
            std::copy(${object}->begin(), ${object}->end(), std::back_inserter(iSignalOutBuffer));
            <#else>
            std::transform(${object}->begin(), ${object}->end(), std::back_inserter(iSignalOutBuffer), [](${templatetypeName} e) { return static_cast<uint8_t>(e); });
            </#if>
        <#else>
            <#if isEnum == false>
            std::copy(iSignalInBuffer.begin(), iSignalInBuffer.end(), ${object}->begin());
            <#else>
            std::transform(iSignalInBuffer.begin(), iSignalInBuffer.end(), ${object}->begin(), [](uint8_t e) { return static_cast<${templatetypeName}>(e); });
            </#if>
        </#if>
            return true;
        }
    </#if>
</#macro>

<#macro GetISignalOutBufferSize type>
    <#switch type.category>
        <#case "VALUE"><@GetISignalOutBufferSizeVALUE type/><#break>
        <#case "STRUCTURE"><@GetISignalOutBufferSizeSTRUCTURE type/><#break>
        <#case "ARRAY"><@GetISignalOutBufferSizeARRAY type/><#break>
        <#case "TYPE_REFERENCE"><@GetISignalOutBufferSizeTYPE_REFERENCE type/><#break>
    </#switch>
</#macro>

<#macro GetISignalOutBufferSizeVALUE type>
    sizeof(<@fulltype type/>)
</#macro>

<#macro GetISignalOutBufferSizeTYPE_REFERENCE type>
    <#--  SWS_VRTE_TOOLING_ENUM_STOP_CON  -->
    <#lt><@GetISignalOutBufferSizeVALUE type/>
</#macro>

<#macro GetISignalOutBufferSizeSTRUCTURE type>
    <#lt>::com::s2s::maxOf(<#list type.subElements as subElement><@GetISignalOutBufferSize subElement.typeReference.typeReference/><#sep>, </#sep></#list>)
</#macro>

<#macro GetISignalOutBufferSizeARRAY type>
    <#list type.templateArguments as templateArgument>
        <#local templatetype=templateArgument.templateType>
    </#list>
    <#lt>(<@GetISignalOutBufferSize templatetype/> * ${type.arraySize.mixedText})
</#macro>

<#macro GenerateS2SSerializeClass eventInfo instance_id signalNames>
class S2S_Serialize_${name}_${eventInfo.shortName}_${instance_id} : public ::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>
{
public:
    <#-- Tested in S2S_Serialization_Deserialization_CT.cpp CorrectBufferSizeValidSignals -->
    size_t GetISignalOutBufferSize() const override
    {
        return <@GetISignalOutBufferSize eventInfo.type/>;
    }

    <#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummySerializers, SerializeInvalidSignalsWrongSignalsName, SerializeInvalidSignalsWrongSignalLength, SerializeValidSignals, SerializeMultipleServiceSameEventName  --->
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const <@fulltype eventInfo.type/>* objectp, const uint32_t iSignalHash, const uint32_t iSignalLength) override
    {
        const std::uint8_t* pdata;
        static_cast<void>(pdata);
        iSignalOutBuffer.resize(0U);
        <@AnalizeDataType eventInfo.type signalNames "objectp"/>
        return false;
    }
};
</#macro>

<#macro GenerateS2SDeserializeClass eventInfo instance_id signalNames>
class S2S_Deserialize_${name}_${eventInfo.shortName}_${instance_id} : public ::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>
{
public:
    <#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummyDeserializers, DeserializeInvalidSignalsWrongSignalNames, DeserializeInvalidSignalsWrongSignalLength, DeserializeValidSignals, DeserializeMultipleServiceSameEventName   --->
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    // coverity[autosar_cpp14_a8_4_10_violation] Changing this to reference gives compiler error Forming reference to void because for methods that have no return we use serializer with void sampleType, refactor in #72627
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, <@fulltype eventInfo.type/>* objectp, const uint32_t iSignalHash, const uint32_t iSignalLength) override 
    {
        <@AnalizeDataType eventInfo.type signalNames "objectp"/>
        return false;
    }
};
</#macro>

<#macro GenerateDummySerializers eventInfo>
class S2S_Serialize_${name}_${eventInfo.shortName}_Dummy : public ::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>
{
public:
    <#-- Tested in S2S_Serialization_Deserialization_CT.cpp CorrectBufferSizeDummy -->
    size_t GetISignalOutBufferSize() const override
    {
        return 0U;
    }

    <#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummySerializers, SerializeInvalidSignalsWrongSignalsName, SerializeInvalidSignalsWrongSignalLength, SerializeValidSignals, SerializeMultipleServiceSameEventName  --->
    //clang-format off
     /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const <@fulltype eventInfo.type/>* objectp, const uint32_t iSignalHash, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalHash);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_${name}_${eventInfo.shortName}_Dummy : public ::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>
{
public:
    <#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummyDeserializers, DeserializeInvalidSignalsWrongSignalNames, DeserializeInvalidSignalsWrongSignalLength, DeserializeValidSignals, DeserializeMultipleServiceSameEventName   --->
    //clang-format off
    /* RULECHECKER_comment(2, 1, check_max_parameters, "Generated code, the number of parameters complexity is not relevant.", true) */
    //clang-format on 
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, <@fulltype eventInfo.type/>* objectp, const uint32_t iSignalHash, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalHash);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};
</#macro>

<#macro GenerateEventGetters eventInfo instanceIds>

<#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummySerializers, SerializeInvalidSignalsWrongSignalsName, SerializeInvalidSignalsWrongSignalLength, SerializeValidSignals, SerializeMultipleServiceSameEventName  --->
static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>> getS2SEventSerializer_${name}_${eventInfo.shortName}(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    <#list instanceIds as id>
    if (${id}U == instanceId)
    {
        return ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Serialize_${name}_${eventInfo.shortName}_${id}>());
    }

    </#list>
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Serialize_${name}_${eventInfo.shortName}_Dummy>());
}

<#--- Tested in S2S_Serialization_Deserialization_CT.cpp TestDummyDeserializers, DeserializeInvalidSignalsWrongSignalNames, DeserializeInvalidSignalsWrongSignalLength, DeserializeValidSignals, DeserializeMultipleServiceSameEventName   --->
static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>> getS2SEventDeserializer_${name}_${eventInfo.shortName}(::com::InstanceId instanceId)
{
    static_cast<void>(instanceId);
    <#list instanceIds as id>
    if (${id}U == instanceId)
    {
        return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Deserialize_${name}_${eventInfo.shortName}_${id}>());
    }
    
    </#list>
    return ara::com::UniquePtr<::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Deserialize_${name}_${eventInfo.shortName}_Dummy>());
}

</#macro>

<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>


#endif // SERVICE_${name?upper_case}_S2S_SERIALIZER_HPP_INCLUDED
