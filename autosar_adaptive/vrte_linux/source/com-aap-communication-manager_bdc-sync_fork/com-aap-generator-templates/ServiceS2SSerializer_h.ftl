<#include "HelperMacros.ftl" ignore_missing=true>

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
</#if>

<#macro AnalizeDataType type signalNames object associatedMember="">
    <#switch type.category>
        <#case "VALUE"><@ProcessVALUE type signalNames object associatedMember/><#break>
        <#case "STRUCTURE"><@ProcessSTRUCTURE type signalNames object associatedMember/><#break>
        <#case "ARRAY"><@ProcessARRAY type signalNames object associatedMember/><#break>
        <#case "TYPE_REFERENCE"><@ProcessTYPE_REFERENCE type signalNames object associatedMember/><#break>
        <#default> # Analyse_Datatype - unsupported unknown type category "${type.category}" <#break>
        </#switch>
</#macro>

<#macro ProcessVALUE type signalNames object associatedMember>
    <#local signalName=getSignalName(associatedMember, signalNames)>
    <#if signalName?has_content>
        if(iSignalName == "${signalName}")
        {
            if(iSignalLength > (sizeof(<@fulltype type/>) * 8))
            {
                return false;
            }
        <#if direction == "serialize">
            pdata = reinterpret_cast<const std::uint8_t*>(${object});
            std::copy(pdata, pdata + sizeof(<@fulltype type/>), std::back_inserter(iSignalOutBuffer));
        <#else>
            *${object} = ::com::s2s::convert<<@fulltype type/>>(iSignalInBuffer, iSignalLength);
        </#if>
            return true;
        }
    </#if>
</#macro>

<#macro ProcessTYPE_REFERENCE type signalNames object associatedMember>
    <@checkForEnum type/>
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
        <@checkForEnum templatetype/>
        <#if type.typeReference?has_content && !(type.typeReference.shortName == "uint8_t")>
            <#stop ", ENUM ${type.typeReference.shortName} must reference a basetype of uint8_t because of SWS_COM_00675.">
        </#if>
        <#local isEnum = true>
    </#if>
    <#if signalName?has_content>
        if(iSignalName == "${signalName}")
        {
            if(iSignalLength > (${object}->size() * 8))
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

<#macro GenerateS2SSerializeClass eventInfo instance_id signalNames>
class S2S_Serialize_${name}_${eventInfo.shortName}_${instance_id} : public ::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>
{
public:
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const <@fulltype eventInfo.type/>* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        const std::uint8_t* pdata;
        static_cast<void>(pdata);
        iSignalOutBuffer.resize(0);
        <@AnalizeDataType eventInfo.type signalNames "objectp"/>
        return false;
    }
};
</#macro>

<#macro GenerateS2SDeserializeClass eventInfo instance_id signalNames>
class S2S_Deserialize_${name}_${eventInfo.shortName}_${instance_id} : public ::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>
{
public:
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, <@fulltype eventInfo.type/>* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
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
    bool GetISignalData(std::vector<uint8_t>& iSignalOutBuffer, const <@fulltype eventInfo.type/>* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override
    {
        static_cast<void>(iSignalOutBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy serializer is used
        return false;
    }
};

class S2S_Deserialize_${name}_${eventInfo.shortName}_Dummy : public ::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>
{
public:
    bool SetISignalData(const std::vector<uint8_t>& iSignalInBuffer, <@fulltype eventInfo.type/>* objectp, const std::string& iSignalName, const uint32_t iSignalLength) override 
    {
        static_cast<void>(iSignalInBuffer);
        static_cast<void>(objectp);
        static_cast<void>(iSignalName);
        static_cast<void>(iSignalLength);
        // add print that dummy deserializer is used
        return false;
    }
};
</#macro>

<#macro GenerateEventGetters eventInfo instanceIds>

static inline ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>> getS2SEventSerializer_${name}_${eventInfo.shortName}(uint16_t instanceId)
{
    static_cast<void>(instanceId);
    <#list instanceIds as id>
    if (${id} == instanceId)
    {
        return ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Serialize_${name}_${eventInfo.shortName}_${id}>());
    }

    </#list>
    return ara::com::UniquePtr<::com::serializer::IS2SSerializer<<@fulltype eventInfo.type/>>>(std::make_unique<S2S_Serialize_${name}_${eventInfo.shortName}_Dummy>());
}

static inline ara::com::UniquePtr<::com::serializer::IS2SDeserializer<<@fulltype eventInfo.type/>>> getS2SEventDeserializer_${name}_${eventInfo.shortName}(uint16_t instanceId)
{
    static_cast<void>(instanceId);
    <#list instanceIds as id>
    if (${id} == instanceId)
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
